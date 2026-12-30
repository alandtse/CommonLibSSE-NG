# Nix sandboxes have no network, so everything that must be downloaded is a
# fixed-output derivation (FOD, pinned by hash). Everything else builds offline.
#
#   nix build .#commonlibsse-ng  # CommonLibSSE (lib, headers, CMake package; offline)
#
# To update a pinned hash: run the build once, and copy the "got:" hash from the error message.
#
# To use this flake in your project include these two lines into your flake.nix
# 1. In flake inputs:
# commonlibsse-ng.url = "github:alandtse/CommonLibSSE-NG";
# 2. Install the package:
# inputs.commonlibsse-ng.packages.${system}.commonlibsse-ng

{
  description = "CommonLibSSE-NG: Linux-host cross-compile to Windows PE (MSVC ABI)";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-26.05";

    # extern/openvr is a git submodule; include it in the flake's source.
    # (Needs Nix >= 2.27.)
    self.submodules = true;
  };

  outputs = { self, nixpkgs }:
    let
      # Wine and the xwin sysroot only make sense on an x86_64 Linux host.
      system = "x86_64-linux";
      pkgs = nixpkgs.legacyPackages.${system};
      inherit (pkgs) lib vcpkg;

      vcpkgRoot = "${vcpkg}/share/vcpkg";

      # nixpkgs' mingw-w64 cross compiler (only used to build fxc2.exe).
      mingw = pkgs.pkgsCross.mingwW64;

      # Attributes that turn a derivation into a fixed-output derivation.
      fixedOutput = hash: {
        outputHashAlgo = "sha256";
        outputHashMode = "recursive";
        outputHash = hash;
      };

      # ====================================================================
      # Pinned sources (plain tarballs: no .git, stable hashes)
      # ====================================================================

      # The vcpkg ports at the commit the project pins as `builtin-baseline`.
      # The real baseline mechanism needs a git checkout of the registry,
      # which is impossible offline, so these ports are used as overlay
      # ports instead (see `crossEnv` and `commonAttrs.postPatch`).
      vcpkgPorts = pkgs.fetchFromGitHub {
        owner = "microsoft";
        repo = "vcpkg";
        rev = "00c5775211f45cd08b37fce0484b4cb940e422ab";
        hash = "sha256-KiJQ821sB89xwsSqM8PRee9mb6QzbQFVEIA1P+v+7xY=";
      };

      # CMakeLists.txt vendors MinHook's hde64 via FetchContent (GIT_TAG
      # v1.3.4). The sandbox cannot clone it, so Nix fetches it and the
      # build points CMake at it with FETCHCONTENT_SOURCE_DIR_HDE64.
      hde64Src = pkgs.fetchFromGitHub {
        owner = "TsudaKageyu";
        repo = "minhook";
        rev = "v1.3.4";
        hash = "sha256-0eGFfg365bb4zic1WTHMvKHbxuhhGp72/clu8OklHXs=";
      };

      # ====================================================================
      # Toolchain
      # ====================================================================

      # Nix's wrapped clang has no clang-cl, so use the unwrapped one. The
      # wrapper normally supplies the resource dir (builtin headers such as
      # intrin.h), so pass it explicitly. lld-link is put on PATH so it is
      # found in every subprocess, including CMake's try_compile.
      clangCl =
        let
          clang = pkgs.clang.cc;
          resourceDir = "${lib.getLib clang}/lib/clang/${lib.versions.major pkgs.clang.version}";
        in
        pkgs.writeShellScriptBin "clang-cl" ''
          export PATH="${lib.makeBinPath [ pkgs.lld ]}:$PATH"

          # llvm-rc (used by CMake to embed manifests) preprocesses .rc files
          # by running `clang-cl --driver-mode=gcc ...`. In that mode the
          # CL-style `/clang:` prefix would be taken for a file name, so use
          # the plain GCC-style flag there.
          case "$*" in
            *--driver-mode=gcc*) resourceFlag="-resource-dir=${resourceDir}" ;;
            *)                   resourceFlag="/clang:-resource-dir=${resourceDir}" ;;
          esac
          exec ${clang}/bin/clang-cl "$resourceFlag" "$@"
        '';

      # The directxtk overlay port builds a tiny fxc2.exe and looks for
      # `x86_64-w64-mingw32-clang++`; we answer with nixpkgs' mingw g++.
      # That GCC uses the mcfgthread thread model, so its library must be on
      # the link path. `-static` keeps fxc2.exe runnable in Wine without the
      # mcfgthread DLL next to it.
      fxc2Compiler = pkgs.writeShellScriptBin "x86_64-w64-mingw32-clang++" ''
        exec ${mingw.stdenv.cc}/bin/x86_64-w64-mingw32-g++ \
          -L${mingw.windows.mcfgthreads}/lib \
          -static \
          "$@"
      '';

      # Appended to the repo's own CMake toolchain file (NixOS workarounds).
      toolchainPatch = pkgs.writeText "nixos-toolchain-patch.cmake" ''

        # --- NixOS: use our wrapper, skip the compiler sanity check ---
        set(CMAKE_C_COMPILER   "${clangCl}/bin/clang-cl")
        set(CMAKE_CXX_COMPILER "${clangCl}/bin/clang-cl")
        set(CMAKE_RC_COMPILER  "${pkgs.llvm}/bin/llvm-rc")
        set(CMAKE_C_COMPILER_WORKS 1)
        set(CMAKE_CXX_COMPILER_WORKS 1)

        # --- NixOS: make sure lld-link is used ---
        set(CMAKE_EXE_LINKER_FLAGS_INIT    "-fuse-ld=lld-link")
        set(CMAKE_SHARED_LINKER_FLAGS_INIT "-fuse-ld=lld-link")
        set(CMAKE_MODULE_LINKER_FLAGS_INIT "-fuse-ld=lld-link")
      '';

      # The tools each build step needs, and nothing more. stdenv already
      # provides gcc, binutils, coreutils, etc. `clangCl` and `fxc2Compiler`
      # are the let-bound wrappers above (they shadow the `with pkgs;` scope).
      # `jq` is in every vcpkg-related list because `postPatch` uses it.
      tools = with pkgs; {
        xwin = [ cargo rustc cacert ];

        # `vcpkg install --only-downloads`: runs the portfiles (CMake script
        # mode) and fetches archives; nothing is compiled.
        vcpkgDownloads = [ vcpkg cmake git cacert jq ];

        # Offline build of the dependencies: cross compiler, archiver/linker,
        # and Wine for fxc2.exe.
        vcpkgDeps = [
          vcpkg
          cmake
          ninja
          git
          pkg-config
          jq
          clangCl
          lld
          llvm
          fxc2Compiler
          wineWow64Packages.stable
        ];

        # CommonLibSSE itself: vcpkg and Wine are not needed any more, the
        # dependencies are already built.
        build = [ cmake ninja jq clangCl lld llvm ];

        # A plugin built against CommonLibSSE (dev shell and `mkPlugin`).
        plugin = [ cmake ninja clangCl lld llvm ];
      };

      # ====================================================================
      # Windows SDK/CRT (FOD: downloads from Microsoft)
      # ====================================================================

      # nixpkgs' xwin (0.7.0) is too old for the current SDK manifest, so
      # the pinned 0.10.0 is built with cargo. stdenv, not stdenvNoCC:
      # cargo needs a C linker.
      xwinSysroot = pkgs.stdenv.mkDerivation ({
        pname = "xwin-sysroot";
        version = "0.10.0";

        nativeBuildInputs = tools.xwin;

        buildCommand = ''
          export CARGO_HOME=$(mktemp -d)
          cargo install xwin --version 0.10.0 --locked --root $TMPDIR/xwin

          # xwin moves files from its cache into the output directory with
          # rename(2), which fails across filesystems (EXDEV): the build dir
          # and /nix/store are not the same mount. So splat next to the cache
          # and copy the finished tree into $out afterwards.
          $TMPDIR/xwin/bin/xwin --accept-license --http-retry 10 \
            --cache-dir $TMPDIR/cache splat \
            --output $TMPDIR/sysroot \
            --include-debug-libs \
            --use-winsysroot-style --preserve-ms-arch-notation

          cp -a $TMPDIR/sysroot $out
        '';
      } // fixedOutput "sha256-PQkDJYviKKRynZ5ARYS+BFcX8cKRitpRrapViTPVQrI=");

      # ====================================================================
      # Shared build environment and attributes
      # ====================================================================

      # Shell snippet sourced by every build step that compiles for Windows.
      # (clang-cl and the fxc2 compiler come from `tools`.)
      crossEnv = ''
        export XWIN_SYSROOT=${xwinSysroot}
        export LLVM_MINGW_BIN=${fxc2Compiler}/bin

        # Headless Wine, used to run fxc2.exe. Skipping Mono/Gecko avoids
        # download prompts.
        export WINEPREFIX="$TMPDIR/wineprefix"
        export WINEARCH=win64
        export WINEDEBUG=-all
        export WINEDLLOVERRIDES="mscoree,mshtml="
        mkdir -p "$WINEPREFIX"

        # vcpkg. VCPKG_ROOT is what the CMake presets use to locate
        # scripts/buildsystems/vcpkg.cmake.
        export VCPKG_ROOT=${vcpkgRoot}
        export VCPKG_FORCE_SYSTEM_BINARIES=1
        export VCPKG_DISABLE_METRICS=1
        overlay="$PWD/examples/linux-cross-compile"
        # Overlay ports are searched in order: the repo's directxtk (patched
        # to run fxc2 under Wine) must come before the baseline ports.
        # cmake/ports holds the ports that exist only in this repository.
        export VCPKG_OVERLAY_PORTS="$overlay/custom-ports:$PWD/cmake/ports:${vcpkgPorts}/ports"
        export VCPKG_OVERLAY_TRIPLETS="$overlay/custom-triplets"
      '';

      # Attributes shared by all three project derivations.
      commonAttrs = {
        version = "0.1.0";
        src = self;
        dontConfigure = true;
        dontFixup = true; # nothing to strip/patchelf in Windows binaries
        hardeningDisable = [ "all" ]; # the cc-wrapper's -fPIC etc. break the MSVC target
        HOME = "/tmp"; # vcpkg keeps its buildtrees in $HOME/.vcpkg

        postPatch = ''
          cat ${toolchainPatch} >> cmake/toolchain-linux-clangcl.cmake

          # `builtin-baseline` needs a git checkout of the vcpkg registry.
          # Drop it, the "version>=" bounds (which need a baseline) and the
          # default registry; the ports at the baseline commit are provided
          # as overlay ports instead (see vcpkgPorts).
          jq 'del(."builtin-baseline") | walk(if type == "object" then del(."version>=") else . end)' \
            vcpkg.json > vcpkg.json.new
          mv vcpkg.json.new vcpkg.json
          echo '{ "default-registry": null }' > vcpkg-configuration.json
        '';
      };

      # Arguments common to `vcpkg install` in the download and build steps.
      vcpkgArgs = downloads: ''
        --triplet x64-windows-clangcl \
        --feature-flags=-compilertracking \
        --binarysource=clear \
        --x-manifest-root . \
        --downloads-root "${downloads}" \
        --vcpkg-root "${vcpkgRoot}"
      '';

      # ====================================================================
      # vcpkg, in two steps
      #
      # Only the downloaded source archives are hashed (they are identical
      # on every run). The compiled libraries are not: they contain
      # timestamps and would make a fixed-output hash change on each build.
      # ====================================================================

      # Step 1 (FOD): download the source archives of all dependencies.
      vcpkgDownloads = pkgs.stdenv.mkDerivation (commonAttrs // {
        pname = "commonlibsse-ng-vcpkg-downloads";
        nativeBuildInputs = tools.vcpkgDownloads;
        dontInstall = true;

        buildPhase = ''
          set -euo pipefail
          ${crossEnv}

          mkdir -p "$out"
          vcpkg install --only-downloads \
            --x-install-root "$TMPDIR/unused-install" \
            ${vcpkgArgs "$out"}

          # Keep only the archives; drop vcpkg's scratch directories.
          rm -rf "$out/temp" "$out/tools"
        '';
      } // fixedOutput "sha256-xa2qO1Iv5jCVsvI09fvZ2004gqSZKhWs3+svhhatY9g=");

      # Step 2 (offline): build all dependencies from those archives.
      vcpkgDeps = pkgs.stdenv.mkDerivation (commonAttrs // {
        pname = "commonlibsse-ng-vcpkg-deps";
        nativeBuildInputs = tools.vcpkgDeps;
        dontInstall = true;

        buildPhase = ''
          set -euo pipefail
          ${crossEnv}

          # vcpkg wants a writable downloads directory.
          cp -r ${vcpkgDownloads} "$TMPDIR/downloads"
          chmod -R u+w "$TMPDIR/downloads"

          # On failure, print the relevant parts of vcpkg's build logs
          # (the Nix log would otherwise only show the last lines).
          dump_logs() {
            echo "===== vcpkg failed; relevant log excerpts ====="
            find "$HOME/.vcpkg/root/buildtrees" -name '*.log' \
                 ! -name '*CMakeConfigureLog*' ! -name '*CMakeOutput*' -print0 2>/dev/null |
              xargs -0 grep -l -E 'CMake Error|error:|fatal error|FAILED:|wine' |
              while read -r f; do
                echo "--- $f ---"
                grep -E -B3 -A8 'CMake Error|error:|fatal error|FAILED:|wine' "$f" | cut -c1-250 | head -60
              done || true

            # Since CMake 3.26 try_compile output ("compiler ABI / compile
            # features failed") goes to CMakeConfigureLog.yaml, not to
            # CMakeError.log, and the grep above skips those files.
            # Only the try_compile events matter; the tail of the file is
            # just find_program search paths.
            echo "===== try_compile events (release configure) ====="
            find "$HOME/.vcpkg/root/buildtrees" -name 'config-*-rel-CMakeConfigureLog.yaml.log' \
                 -path '*directxtk*' -print0 2>/dev/null |
              xargs -0 -r grep -h -A45 'try_compile' | cut -c1-300 | head -200 || true
          }

          if ! vcpkg install \
            --x-install-root "$out" \
            ${vcpkgArgs "$TMPDIR/downloads"}
          then
            dump_logs
            exit 1
          fi
        '';
      });

      # ====================================================================
      # The library itself (offline)
      # ====================================================================
      commonlibsse-ng = pkgs.stdenv.mkDerivation (commonAttrs // {
        pname = "commonlibsse-ng";
        nativeBuildInputs = tools.build;

        buildPhase = ''
          set -euo pipefail
          ${crossEnv}

          # These are CMake variables, not environment variables: without
          # them vcpkg's toolchain file would run `vcpkg install` again.
          # FETCHCONTENT_* make CMake use the Nix-fetched hde64 sources and
          # fail fast on any other download attempt.
          cmake --preset build-release-linux-clangcl-vcpkg-all \
            -DVCPKG_MANIFEST_INSTALL=OFF \
            -DVCPKG_INSTALLED_DIR=${vcpkgDeps} \
            -DFETCHCONTENT_SOURCE_DIR_HDE64=${hde64Src} \
            -DFETCHCONTENT_FULLY_DISCONNECTED=ON

          # Build only the library. The test executable is a Windows .exe,
          # and Catch2's post-link test discovery would try to run it on Linux.
          cmake --build --preset release-linux-clangcl-vcpkg-all --target CommonLibSSE
        '';

        # Install the whole package (library, headers, CMake config), plus
        # the patched toolchain file so plugin builds use the same compiler
        # setup (its Nix store paths are baked in by `postPatch`).
        installPhase = ''
          set -euo pipefail

          cmake --install build/release-linux-clangcl-vcpkg-all --prefix $out

          mkdir -p $out/share/commonlibsse-ng
          cp -r cmake $out/share/commonlibsse-ng/
        '';
      });

      # ====================================================================
      # For plugin authors
      # ====================================================================

      # Environment for building a plugin against CommonLibSSE. CMake reads
      # CMAKE_TOOLCHAIN_FILE (>= 3.21) and CMAKE_PREFIX_PATH from the
      # environment, so a plain `cmake -S . -B build` needs no extra flags.
      pluginEnv = ''
        export XWIN_SYSROOT=${xwinSysroot}
        export CMAKE_TOOLCHAIN_FILE=${commonlibsse-ng}/share/commonlibsse-ng/cmake/toolchain-linux-clangcl.cmake
        export CMAKE_PREFIX_PATH="${commonlibsse-ng}:${vcpkgDeps}/x64-windows-clangcl''${CMAKE_PREFIX_PATH:+:$CMAKE_PREFIX_PATH}"
      '';

      # Build a plugin in the Nix sandbox. Any other mkDerivation attribute
      # can be passed and overrides the defaults.
      #
      #   commonlibsse-ng.lib.mkPlugin { pname = "my-plugin"; src = self; }
      mkPlugin = { cmakeFlags ? [ ], ... }@args:
        pkgs.stdenv.mkDerivation ({
          version = "0.1.0";
          nativeBuildInputs = tools.plugin;
          dontConfigure = true;
          dontFixup = true;
          hardeningDisable = [ "all" ];

          buildPhase = ''
            set -euo pipefail
            ${pluginEnv}

            cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release \
              ${lib.escapeShellArgs cmakeFlags}
            cmake --build build
          '';

          installPhase = ''
            cmake --install build --prefix $out
          '';
        } // removeAttrs args [ "cmakeFlags" ]);
    in
    {
      packages.${system} = {
        xwin-sysroot = xwinSysroot;
        vcpkg-downloads = vcpkgDownloads;
        vcpkg-deps = vcpkgDeps;
        inherit commonlibsse-ng;
        default = commonlibsse-ng;
      };

      lib = { inherit mkPlugin; };

      formatter.${system} = pkgs.nixpkgs-fmt;
    };
}
