## [23.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v22.8.1...v23.0.0) (2027-01-01)

### ⚠ BREAKING CHANGES

* sync powerof3 dev (#689)
* Unk_27, Unk_28 and Unk_29 are RecreateWorldData,
Initialize(void*) and Convert(uint32_t, void*).

Co-Authored-By: Claude Sonnet 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01LPZxBTZAG1KzmpP4rHkQqS
* hkbCharacterSetup 0x48 is mirroredSkeleton and 0x50
is characterPropertyIdMap; unscaledAnimationSkeleton is gone.

Co-Authored-By: Claude Sonnet 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01LPZxBTZAG1KzmpP4rHkQqS
* many members and virtuals take PO3's names (bhk,
hkb, Havok cinfo, combat, land and RaceSexMenu types).
RaceMenuSlider is now RaceSexMenu::MorphSlider. Two names are reused
and still compile with a new meaning: MorphSlider::value is the old
currentValue (the old value is position), and
hkbRagdollDriver::worldFromModelModeData is the member at 0x50 (the
old one at 0x14 is defaultWorldFromModelModeData).
SubtitleManager::RemoveSubtitle is HideSubtitle.
PlayerCharacter::GetEquippedWeaponsDamage is GetInventoryDisplayDamage.

Co-Authored-By: Claude Sonnet 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01LPZxBTZAG1KzmpP4rHkQqS
* Actor::TryStagger and RE::FlashHUDMeter are removed.
Use Actor::Stagger and HUDMenu::FlashMeter.

Co-Authored-By: Claude Sonnet 5.6 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01LPZxBTZAG1KzmpP4rHkQqS

### Features

* add older powerof3 members ([f785a3e](https://github.com/alandtse/CommonLibSSE-NG/commit/f785a3e156476c95d048729a2f514d6daa90c0d5))
* define SeenData and cell max heights ([#687](https://github.com/alandtse/CommonLibSSE-NG/issues/687)) ([5066e17](https://github.com/alandtse/CommonLibSSE-NG/commit/5066e173003759858d6c603f215f45daa78cebef))
* havok stuff ([9488b24](https://github.com/alandtse/CommonLibSSE-NG/commit/9488b245c966cda31522db928886c36e8f1d36dd))
* misc havok RE ([14ed30d](https://github.com/alandtse/CommonLibSSE-NG/commit/14ed30dddcd55c79ef9ea5e5bc3db38629c82e02))
* misc havok RE ([73e79f3](https://github.com/alandtse/CommonLibSSE-NG/commit/73e79f33a014fdfebbfaee1c8e51ef7f8c8415dc))
* misc RE ([49e0c1c](https://github.com/alandtse/CommonLibSSE-NG/commit/49e0c1c212d23898315fad80aea81c70e938bf30))
* RE BSTasklet, use REX in some classes ([6910220](https://github.com/alandtse/CommonLibSSE-NG/commit/69102202fc37259bc3322a6c071f4a9099ff1ca0))
* RE CellMopp and related ([9e04607](https://github.com/alandtse/CommonLibSSE-NG/commit/9e04607e43b2fb7d03d27872e0415ade630e5ce7))
* RE some Ni stuff ([04d54fa](https://github.com/alandtse/CommonLibSSE-NG/commit/04d54fa0e193b2415679b15459686f3bb23a3ee5))
* sync powerof3 dev ([#689](https://github.com/alandtse/CommonLibSSE-NG/issues/689)) ([081faf8](https://github.com/alandtse/CommonLibSSE-NG/commit/081faf80e878fb808ac8b37d048310d4c8e0921b))
* sync powerof3 dev helpers ([ed5bff0](https://github.com/alandtse/CommonLibSSE-NG/commit/ed5bff0690a4bc75f5d97b7077e1158bb3a887d0))
* TESTrapListener and related ([791e21c](https://github.com/alandtse/CommonLibSSE-NG/commit/791e21c167f39e0c5f54aa6910a108a6278ff7ff))

### Bug Fixes

* add SE ids for barter and weapon damage ([#688](https://github.com/alandtse/CommonLibSSE-NG/issues/688)) ([0056e2b](https://github.com/alandtse/CommonLibSSE-NG/commit/0056e2b5fc1de78925c1fe431f72e6f1eef489f1))
* correct HandleHits parameter type ([#698](https://github.com/alandtse/CommonLibSSE-NG/issues/698)) ([ee7f0eb](https://github.com/alandtse/CommonLibSSE-NG/commit/ee7f0eb43a875f3d8bcefddae3ccb58b5d358ab7))
* correct hkbCharacterSetup and bhkPCollisionObject ([9e36d41](https://github.com/alandtse/CommonLibSSE-NG/commit/9e36d41036e6faddeea48103b5e2005f3cde3faa))
* correct hkbProjectStringData paths ([#691](https://github.com/alandtse/CommonLibSSE-NG/issues/691)) ([f763172](https://github.com/alandtse/CommonLibSSE-NG/commit/f763172f2e36a3090c03e72bc1f8da4f0ba32fcb))
* minor fixes ([db72144](https://github.com/alandtse/CommonLibSSE-NG/commit/db721442b57943053d2d2964b412ba6631f38a2b))
* minor issues ([441a9d0](https://github.com/alandtse/CommonLibSSE-NG/commit/441a9d0be504d1f840ff38f99bc5d3b095082bd5))
* NiStringsExtraData funcs ([12ee112](https://github.com/alandtse/CommonLibSSE-NG/commit/12ee112b2a05644928e5517bf9b75245870648a3))
* override ZoneEntry::Run in TrapEntry ([cfba541](https://github.com/alandtse/CommonLibSSE-NG/commit/cfba54109b5ce312f3cb1d5689fffc812e695c58))
* remove duplicate FlashHUDMeter ([275a00e](https://github.com/alandtse/CommonLibSSE-NG/commit/275a00e370f699e64348ff5eaaa149a7152f7435))
* remove duplicate Stagger func ([44ed662](https://github.com/alandtse/CommonLibSSE-NG/commit/44ed66263748a931bb959349ad1fc11ba2cd7dc3))
* some includes ([aa0f278](https://github.com/alandtse/CommonLibSSE-NG/commit/aa0f2786387a7bcad633bea69d016806a4de38bd))
* some wrong IDs ([5266eea](https://github.com/alandtse/CommonLibSSE-NG/commit/5266eea6c1671d30028fa0dba9872dcd0de81711))

### Code Refactoring

* adopt powerof3 names and members ([bc1e3d9](https://github.com/alandtse/CommonLibSSE-NG/commit/bc1e3d95aaf77db0485867f0421f9cc0f15de626))
* drop duplicate wrappers, as po3 did ([7ed180a](https://github.com/alandtse/CommonLibSSE-NG/commit/7ed180a97b4e4fa284a76dcc4a8fa1317a1862f0))
* name NiCollisionObject slots 27-29 ([791af94](https://github.com/alandtse/CommonLibSSE-NG/commit/791af94f01a9f80277a323abd4034f5a05b5d4e5))

## [22.8.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v22.8.0...v22.8.1) (2027-01-01)

### Bug Fixes

* correct texture slots, LOD flags, gamepad ([#696](https://github.com/alandtse/CommonLibSSE-NG/issues/696)) ([391ff59](https://github.com/alandtse/CommonLibSSE-NG/commit/391ff597c21884294f0e0d8c0b87c42c2e53cbaf))
* **re:** correct signatures found by an audit ([#697](https://github.com/alandtse/CommonLibSSE-NG/issues/697)) ([50e6d06](https://github.com/alandtse/CommonLibSSE-NG/commit/50e6d0656685864f9b477ed66653c50804504fd6))

## [22.8.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v22.7.0...v22.8.0) (2026-12-31)

### Features

* add grass and decal bindings from fork ([#694](https://github.com/alandtse/CommonLibSSE-NG/issues/694)) ([df0d08f](https://github.com/alandtse/CommonLibSSE-NG/commit/df0d08ff00461c1cade27425b78775a3fad2ea54))

### Bug Fixes

* **re:** take the lock for extra data ([#692](https://github.com/alandtse/CommonLibSSE-NG/issues/692)) ([82335c2](https://github.com/alandtse/CommonLibSSE-NG/commit/82335c240015c18584e0c5a17642e9deec1ee5a5))
* skip release of a null instruction string ([#695](https://github.com/alandtse/CommonLibSSE-NG/issues/695)) ([119b450](https://github.com/alandtse/CommonLibSSE-NG/commit/119b450b3bc7890f26175a262b0918648bed62a5))
* **skse:** read the plugin version everywhere ([#693](https://github.com/alandtse/CommonLibSSE-NG/issues/693)) ([868309b](https://github.com/alandtse/CommonLibSSE-NG/commit/868309be440840e7b727e7ba34fe9495ba1383fc))

## [22.7.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v22.6.0...v22.7.0) (2026-12-30)

### Features

* add cell flag and navmesh bindings ([#685](https://github.com/alandtse/CommonLibSSE-NG/issues/685)) ([77c5377](https://github.com/alandtse/CommonLibSSE-NG/commit/77c537700592af8cb3218d457bfd8dc969d78866))
* add land buffer fields and methods ([#686](https://github.com/alandtse/CommonLibSSE-NG/issues/686)) ([143bef9](https://github.com/alandtse/CommonLibSSE-NG/commit/143bef945041edf3eeeeb841fcae733efdba058a))

## [22.6.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v22.5.0...v22.6.0) (2026-12-27)

### Features

* add faction attack and murder flags ([#683](https://github.com/alandtse/CommonLibSSE-NG/issues/683)) ([140435e](https://github.com/alandtse/CommonLibSSE-NG/commit/140435eeb341ce6f14f35e0049151522abc59352))

### Bug Fixes

* **re:** include FormTraits in TESObjectCELL ([#682](https://github.com/alandtse/CommonLibSSE-NG/issues/682)) ([031b407](https://github.com/alandtse/CommonLibSSE-NG/commit/031b40717ab7cfbeeb99111a9dd0993a9832baf6))

## [22.5.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v22.4.2...v22.5.0) (2026-12-26)

### Features

* add Actor movement controller methods ([#678](https://github.com/alandtse/CommonLibSSE-NG/issues/678)) ([8b403f7](https://github.com/alandtse/CommonLibSSE-NG/commit/8b403f71f20effe0e610a38b0127a025eff2a12c))
* add terrain quad texture methods ([#681](https://github.com/alandtse/CommonLibSSE-NG/issues/681)) ([514bebc](https://github.com/alandtse/CommonLibSSE-NG/commit/514bebc75349885c6ab3919ac8aacc528b2b9ad0))
* add timed update and casting methods ([#679](https://github.com/alandtse/CommonLibSSE-NG/issues/679)) ([5aeb3a5](https://github.com/alandtse/CommonLibSSE-NG/commit/5aeb3a5d9ec44bed63a12e615e18c6ec59292c16))

### Bug Fixes

* **re:** count land data in VertexDesc::GetSize ([#680](https://github.com/alandtse/CommonLibSSE-NG/issues/680)) ([bfdd5d8](https://github.com/alandtse/CommonLibSSE-NG/commit/bfdd5d851aac46732e4627dbf6afb8fdf21467b6))

## [22.4.2](https://github.com/alandtse/CommonLibSSE-NG/compare/v22.4.1...v22.4.2) (2026-12-26)

### Bug Fixes

* correct ShadowSceneNode::AddLight signature ([#676](https://github.com/alandtse/CommonLibSSE-NG/issues/676)) ([7e352e5](https://github.com/alandtse/CommonLibSSE-NG/commit/7e352e5cbff202ae8a11ab434da3d8627530ef03))
* **re:** correct NiFastATan2 near the main axis ([#677](https://github.com/alandtse/CommonLibSSE-NG/issues/677)) ([33ba882](https://github.com/alandtse/CommonLibSSE-NG/commit/33ba882a7cc99c92742d46ce809c23305bb3d93f))
* **re:** type MapMenuMarker data correctly ([#675](https://github.com/alandtse/CommonLibSSE-NG/issues/675)) ([c11dddd](https://github.com/alandtse/CommonLibSSE-NG/commit/c11dddda543d94056f48af134701e2392d755944))
* **re:** type the projectile light as NiLight ([#674](https://github.com/alandtse/CommonLibSSE-NG/issues/674)) ([0b9dcbc](https://github.com/alandtse/CommonLibSSE-NG/commit/0b9dcbc9c540ada5e17ddd20b45095eeeb71141d))

## [22.4.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v22.4.0...v22.4.1) (2026-12-25)

### Bug Fixes

* **actor:** count gold without the default object ([#673](https://github.com/alandtse/CommonLibSSE-NG/issues/673)) ([091c2cd](https://github.com/alandtse/CommonLibSSE-NG/commit/091c2cd0264fc55654510ee85e493aa4118316ee))
* **re:** store batch renderer groups inline ([#670](https://github.com/alandtse/CommonLibSSE-NG/issues/670)) ([788350e](https://github.com/alandtse/CommonLibSSE-NG/commit/788350e9346d07a0493ed9f04b3de402648e46d8))
* **re:** type MapMenuMarker::customMarker as BSFixedString ([#671](https://github.com/alandtse/CommonLibSSE-NG/issues/671)) ([b89e10d](https://github.com/alandtse/CommonLibSSE-NG/commit/b89e10d0471ff6d53623383f200de043018ef73d))

## [22.4.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v22.3.0...v22.4.0) (2026-12-23)

### Features

* name save content check fields ([#666](https://github.com/alandtse/CommonLibSSE-NG/issues/666)) ([0f0b460](https://github.com/alandtse/CommonLibSSE-NG/commit/0f0b46018fb5b1747bf8865e18477016716fce9d))
* name the save change form header ([#667](https://github.com/alandtse/CommonLibSSE-NG/issues/667)) ([bed3941](https://github.com/alandtse/CommonLibSSE-NG/commit/bed39412ada7f7a31c483b6b470a578b5c8f10a4))
* **re:** name the VR magic aim virtuals ([#656](https://github.com/alandtse/CommonLibSSE-NG/issues/656)) ([7de4474](https://github.com/alandtse/CommonLibSSE-NG/commit/7de4474379e3b8cd1cc76ff81d766af846b7224b))
* sync powerof3 dev helpers ([dc9cb81](https://github.com/alandtse/CommonLibSSE-NG/commit/dc9cb8172e8749d9a8f436009275bb3ebc9f0092))
* sync powerof3 dev helpers ([#664](https://github.com/alandtse/CommonLibSSE-NG/issues/664)) ([827542c](https://github.com/alandtse/CommonLibSSE-NG/commit/827542cae24580384bb3d207d00ae96f09f79578))

### Bug Fixes

* **cmake:** set CMP0135 for FetchContent ([#652](https://github.com/alandtse/CommonLibSSE-NG/issues/652)) ([45261d8](https://github.com/alandtse/CommonLibSSE-NG/commit/45261d8e1eea1c482d25f9cc515ec9dead08c656))
* correct BGSTerrainNode children type ([#669](https://github.com/alandtse/CommonLibSSE-NG/issues/669)) ([a78c97f](https://github.com/alandtse/CommonLibSSE-NG/commit/a78c97fa064bdbe54b635fc6ae744d5abcb6549b))
* **re:** name detection and movement slots ([#661](https://github.com/alandtse/CommonLibSSE-NG/issues/661)) ([497d813](https://github.com/alandtse/CommonLibSSE-NG/commit/497d8135bc9dd74b212d222e1f59373622902c77))
* **re:** name the MagicCaster states ([#655](https://github.com/alandtse/CommonLibSSE-NG/issues/655)) ([4b81186](https://github.com/alandtse/CommonLibSSE-NG/commit/4b81186e6614c7844dc23acce15ff52fe9cebe04))
* **re:** pass the arguments of four Actor slots ([#658](https://github.com/alandtse/CommonLibSSE-NG/issues/658)) ([571ad53](https://github.com/alandtse/CommonLibSSE-NG/commit/571ad53439ae986a04e7557898a110e90f3b87a2))
* **re:** type placeholder and stub virtuals ([#665](https://github.com/alandtse/CommonLibSSE-NG/issues/665)) ([ad05da5](https://github.com/alandtse/CommonLibSSE-NG/commit/ad05da5ba2d1e5c01d726a3a7245fa951888e03e))
* **re:** type the ActorPackageData virtuals ([#662](https://github.com/alandtse/CommonLibSSE-NG/issues/662)) ([3eb6223](https://github.com/alandtse/CommonLibSSE-NG/commit/3eb62239a5e09853f1bdbeed57db9af7880dc5cf))
* **re:** type the BGSSceneAction virtuals ([#660](https://github.com/alandtse/CommonLibSSE-NG/issues/660)) ([0f8815e](https://github.com/alandtse/CommonLibSSE-NG/commit/0f8815ead5716a2427dcd49b6785f9cc11f10ec5))
* **re:** type the IProcedureTreeItem virtuals ([#659](https://github.com/alandtse/CommonLibSSE-NG/issues/659)) ([b198706](https://github.com/alandtse/CommonLibSSE-NG/commit/b198706cfdb35282073776eb22efef55becc0be4))
* use the runtime-correct Actor bases ([0249495](https://github.com/alandtse/CommonLibSSE-NG/commit/0249495f7140649385ede745cb1c06aff90e77bb))

## [22.3.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v22.2.0...v22.3.0) (2026-12-22)

### Features

* add BGSListForm::RemoveAddedForm ([#654](https://github.com/alandtse/CommonLibSSE-NG/issues/654)) ([103634b](https://github.com/alandtse/CommonLibSSE-NG/commit/103634b68ad39cb731fe7dc347fa0ce74d8c0aa9)), closes [#617](https://github.com/alandtse/CommonLibSSE-NG/issues/617)

### Bug Fixes

* build SE plus VR without AE ([#663](https://github.com/alandtse/CommonLibSSE-NG/issues/663)) ([e5646ba](https://github.com/alandtse/CommonLibSSE-NG/commit/e5646ba4ceed85822c0e77a825f4e51fcb466b5a)), closes [#617](https://github.com/alandtse/CommonLibSSE-NG/issues/617)
* **re:** call the right slots for overloads ([#653](https://github.com/alandtse/CommonLibSSE-NG/issues/653)) ([8fa9a3f](https://github.com/alandtse/CommonLibSSE-NG/commit/8fa9a3f9da6a70480eaa63b8c0239e7e87348f07)), closes [#145](https://github.com/alandtse/CommonLibSSE-NG/issues/145) [#166](https://github.com/alandtse/CommonLibSSE-NG/issues/166)

## [22.2.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v22.1.0...v22.2.0) (2026-12-21)

### Features

* add distant object block Load binding ([#650](https://github.com/alandtse/CommonLibSSE-NG/issues/650)) ([a270026](https://github.com/alandtse/CommonLibSSE-NG/commit/a270026ce15ce9d95b5beb8fb03a0539454b0d6e))

## [22.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v22.0.0...v22.1.0) (2026-12-20)

### Features

* add pay fine and container functions ([#648](https://github.com/alandtse/CommonLibSSE-NG/issues/648)) ([cb09033](https://github.com/alandtse/CommonLibSSE-NG/commit/cb09033d61a308f1caf5a455f4f2c5d5c8af765f))
* **renderer:** add DDS texture load bindings ([#649](https://github.com/alandtse/CommonLibSSE-NG/issues/649)) ([17f2ea1](https://github.com/alandtse/CommonLibSSE-NG/commit/17f2ea1c0eb751e234b5796407b1a3b74aa6cbfe))

## [22.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v21.1.0...v22.0.0) (2026-12-19)

### ⚠ BREAKING CHANGES

* **vm:** IForEachScriptObjectFunctor::Visit now takes a second parameter, bool a_diskLoaded. Add it to any override of Visit and rebuild.

### Features

* add FaceGen tri morph data types ([#646](https://github.com/alandtse/CommonLibSSE-NG/issues/646)) ([e840025](https://github.com/alandtse/CommonLibSSE-NG/commit/e8400252cd7847d37f1706fbd5ba6f50d28fd4f9))
* **vm:** RE VR vfuncs and fix script functor ([#642](https://github.com/alandtse/CommonLibSSE-NG/issues/642)) ([484ac0e](https://github.com/alandtse/CommonLibSSE-NG/commit/484ac0ee56653aab2dd3410b95ecf97e218efd88))

### Bug Fixes

* **bstarray:** keep aliased args valid ([#647](https://github.com/alandtse/CommonLibSSE-NG/issues/647)) ([d859c14](https://github.com/alandtse/CommonLibSSE-NG/commit/d859c14d5eef713e3677133d82b5a715b7aa08a9))
* **bstarray:** Use local capacity for small array ([#643](https://github.com/alandtse/CommonLibSSE-NG/issues/643)) ([41f29b9](https://github.com/alandtse/CommonLibSSE-NG/commit/41f29b96c5ff19733f9b67701280c09aa43098d7))
* **bstarray:** use memmove to shift in emplace ([#645](https://github.com/alandtse/CommonLibSSE-NG/issues/645)) ([b9ab7d0](https://github.com/alandtse/CommonLibSSE-NG/commit/b9ab7d01479f68d85a05158d4a2d8314a2ef1d5f))

## [21.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v21.0.0...v21.1.0) (2026-12-19)

### Features

* **objecttypeinfo:** add spans and lookups ([#640](https://github.com/alandtse/CommonLibSSE-NG/issues/640)) ([eb109d5](https://github.com/alandtse/CommonLibSSE-NG/commit/eb109d5b89d581fce5eed15b92a6d52ddbed403f))

### Bug Fixes

* declare IsValidLight on BSShaderProperty ([#638](https://github.com/alandtse/CommonLibSSE-NG/issues/638)) ([8df2dff](https://github.com/alandtse/CommonLibSSE-NG/commit/8df2dff013033a43022bc8eb2198adb4ad3df4e3))
* pass frame interval to menu Advance ([#644](https://github.com/alandtse/CommonLibSSE-NG/issues/644)) ([ad8a008](https://github.com/alandtse/CommonLibSSE-NG/commit/ad8a008073e473335084a5b351cb7f35b0ed4939)), closes [#639](https://github.com/alandtse/CommonLibSSE-NG/issues/639)

## [21.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v20.3.0...v21.0.0) (2026-12-18)

### ⚠ BREAKING CHANGES

* BGSFootIkRaycastInterfaceDB::raycastData is now a BSTArray and the class grows from 0x50 to 0x58. Replace any hkArray-specific use (naming the type or its private fields) with the BSTArray equivalent and rebuild.

### Bug Fixes

* correct raycast DB array and Hazard flags ([#637](https://github.com/alandtse/CommonLibSSE-NG/issues/637)) ([87f478b](https://github.com/alandtse/CommonLibSSE-NG/commit/87f478b75e4303dcf72f24a412140a362f18ea1c))

## [20.3.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v20.2.0...v20.3.0) (2026-12-17)

### Features

* std hashing for BSFixedString ([#635](https://github.com/alandtse/CommonLibSSE-NG/issues/635)) ([739ea7d](https://github.com/alandtse/CommonLibSSE-NG/commit/739ea7d03fb4dd449d4f5d30693dcc8332672118))

## [20.2.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v20.1.0...v20.2.0) (2026-12-17)

### Features

* add hazard flags, missing from sync with po3 ([#634](https://github.com/alandtse/CommonLibSSE-NG/issues/634)) ([87c5100](https://github.com/alandtse/CommonLibSSE-NG/commit/87c51006d52df693e19eedcf032005ea4d3f338a))

## [20.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v20.0.0...v20.1.0) (2026-12-13)

### Features

* add HavokHitJob, HavokHitJobs, VRMeleeData ([#630](https://github.com/alandtse/CommonLibSSE-NG/issues/630)) ([a2167a1](https://github.com/alandtse/CommonLibSSE-NG/commit/a2167a146c15223aa2b4f263ce7eab2e2c6a7bb4))
* add ShadowSceneNode light removal funcs ([#631](https://github.com/alandtse/CommonLibSSE-NG/issues/631)) ([de56ef9](https://github.com/alandtse/CommonLibSSE-NG/commit/de56ef97d19c6c9efec47c0c1309f099e7e71aa3))

### Bug Fixes

* **camera:** fix FreeCameraState and NiCamera VR ([#633](https://github.com/alandtse/CommonLibSSE-NG/issues/633)) ([eb953ae](https://github.com/alandtse/CommonLibSSE-NG/commit/eb953aee6a9cecdcb1816f2b900e1cb660395ef8))
* **registration:** queue unique events by FormID ([#632](https://github.com/alandtse/CommonLibSSE-NG/issues/632)) ([1db7126](https://github.com/alandtse/CommonLibSSE-NG/commit/1db7126344c7d6d1d6c422a734020061148f4cfb))

## [20.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v19.0.0...v20.0.0) (2026-12-08)

### ⚠ BREAKING CHANGES

* ADDON_DATA::Flag::kAlwaysLoaded is now 1 << 1 (was 3) and kMasterParticleSystem is added as 1 << 0.
* the three renamed manager members change type and name; any code reading them as BSMasterParticleSystem* was wrong. unk0D0 is a placeholder rename.

### Features

* add BSParticleShader ([#620](https://github.com/alandtse/CommonLibSSE-NG/issues/620)) ([84ef092](https://github.com/alandtse/CommonLibSSE-NG/commit/84ef09230142e05729a70d187f837dda5cb94ff8))
* add BSParticleShaderGeometry ([#621](https://github.com/alandtse/CommonLibSSE-NG/issues/621)) ([def40bf](https://github.com/alandtse/CommonLibSSE-NG/commit/def40bf3ca9b8bf0becea8120381a47ad6def1fb))
* add effect shader factory functions ([#626](https://github.com/alandtse/CommonLibSSE-NG/issues/626)) ([1706aa9](https://github.com/alandtse/CommonLibSSE-NG/commit/1706aa91636b035c83dd807f3f427f074d98900b))
* add effect shader helper functions ([#625](https://github.com/alandtse/CommonLibSSE-NG/issues/625)) ([b63153e](https://github.com/alandtse/CommonLibSSE-NG/commit/b63153e406e6fc361223a526e4abd7ea7cef7ef6))
* add emitter particle data init ([#627](https://github.com/alandtse/CommonLibSSE-NG/issues/627)) ([4435a4d](https://github.com/alandtse/CommonLibSSE-NG/commit/4435a4dec5682cacc8b389bb8637a135869b99d5))
* add NiPSys modifier and emitter classes ([#618](https://github.com/alandtse/CommonLibSSE-NG/issues/618)) ([9079126](https://github.com/alandtse/CommonLibSSE-NG/commit/9079126910dc0d9bb84886775e318a26074f25c3))
* add particle system manager functions ([#628](https://github.com/alandtse/CommonLibSSE-NG/issues/628)) ([c27ba37](https://github.com/alandtse/CommonLibSSE-NG/commit/c27ba37252b569081d4970cfc191b7109ea60ea7))
* add shader effect attach functions ([#624](https://github.com/alandtse/CommonLibSSE-NG/issues/624)) ([fcb3c69](https://github.com/alandtse/CommonLibSSE-NG/commit/fcb3c6941a240b0f55f9cbf7f2c70d806f410d5a))
* add shader particle emitters ([#619](https://github.com/alandtse/CommonLibSSE-NG/issues/619)) ([f01723f](https://github.com/alandtse/CommonLibSSE-NG/commit/f01723f5e16ad3da8e81eb5131d6d91bf7eb9cfe))

### Bug Fixes

* correct addon node flags and add wrappers ([#629](https://github.com/alandtse/CommonLibSSE-NG/issues/629)) ([8a4371a](https://github.com/alandtse/CommonLibSSE-NG/commit/8a4371a58d73d7440f4bb3c1bd1d64d7e2e2f0d4))

## [19.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v18.0.0...v19.0.0) (2026-12-05)

### ⚠ BREAKING CHANGES

* **rel:** `STATIC_ASSERT_SIZE` without a Flat or All size now checks a lower bound in flatrim and all-runtime builds, and `ExtraDataList`, `TESObjectREFR`, `TESObjectCELL` and their subclasses are larger in those builds.

### Features

* port 1.6.1170 functions from powerof3 ([#616](https://github.com/alandtse/CommonLibSSE-NG/issues/616)) ([f41fad3](https://github.com/alandtse/CommonLibSSE-NG/commit/f41fad3df307ed3394086670a200a4fa63b08395))

### Bug Fixes

* build with fmt-based spdlog, gate bundle ([#614](https://github.com/alandtse/CommonLibSSE-NG/issues/614)) ([513987f](https://github.com/alandtse/CommonLibSSE-NG/commit/513987f6d01bd48d9792567be21b751c2f473cef))
* **rel:** size multi-runtime types to largest ([#613](https://github.com/alandtse/CommonLibSSE-NG/issues/613)) ([7c115b4](https://github.com/alandtse/CommonLibSSE-NG/commit/7c115b49aea04046a9d394046d77941d0087af35))

## [18.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v17.0.0...v18.0.0) (2026-12-05)

### ⚠ BREAKING CHANGES

* **unlinkedtypes:** UnlinkedTypes::Function::isPropertyFunction is now
functionType (IFunction::FunctionType), FunctionDebugInfo::functionType
is now IFunction::FunctionType, and UnlinkedTypes::Function can no
longer be copied.

### Features

* **bhkWorld:** name bhkWorld::StepSimulation ([#600](https://github.com/alandtse/CommonLibSSE-NG/issues/600)) ([828f9d1](https://github.com/alandtse/CommonLibSSE-NG/commit/828f9d1bd42bb7494167055a33558bd17b692b2f))
* BSTSmartPointer hashing ([#605](https://github.com/alandtse/CommonLibSSE-NG/issues/605)) ([43b826a](https://github.com/alandtse/CommonLibSSE-NG/commit/43b826ad3f53a44db156158b37a519c8d535314a))
* **havok:** add Havok simulation classes ([#601](https://github.com/alandtse/CommonLibSSE-NG/issues/601)) ([97882b8](https://github.com/alandtse/CommonLibSSE-NG/commit/97882b8d560f2184a8b041ffdb3d943bc6fab58f))
* name TESWaterSystem members ([#602](https://github.com/alandtse/CommonLibSSE-NG/issues/602)) ([285413d](https://github.com/alandtse/CommonLibSSE-NG/commit/285413d6ba6976faaff57848e35e05ebef840fe3))
* **state:** add CameraStateData runtime accessors ([#603](https://github.com/alandtse/CommonLibSSE-NG/issues/603)) ([8825952](https://github.com/alandtse/CommonLibSSE-NG/commit/8825952e100da66d52028701b03591297cea61c5))
* **unlinkedtypes:** concrete function ([#606](https://github.com/alandtse/CommonLibSSE-NG/issues/606)) ([de79c25](https://github.com/alandtse/CommonLibSSE-NG/commit/de79c25798978e1b92cc02d1fd85e52b9d768006))

### Bug Fixes

* **arma:** use native IsValidRace ([#608](https://github.com/alandtse/CommonLibSSE-NG/issues/608)) ([8cb94f9](https://github.com/alandtse/CommonLibSSE-NG/commit/8cb94f9352eafa49d48a59e010d7e1c1577c9643))
* **variable:** intern empty string in SetString ([#612](https://github.com/alandtse/CommonLibSSE-NG/issues/612)) ([58b6289](https://github.com/alandtse/CommonLibSSE-NG/commit/58b628966c1729c4c2e80b561f97f92af8b295df))
* **variable:** intern empty string when assigning ([#607](https://github.com/alandtse/CommonLibSSE-NG/issues/607)) ([7875036](https://github.com/alandtse/CommonLibSSE-NG/commit/78750360ba3945bb33eb074a446ecc61aed16102))

## [17.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.13.0...v17.0.0) (2026-11-30)

### ⚠ BREAKING CHANGES

* REX now comes from commonlib-shared, which consumers must provide (overlay ports are in cmake/ports; the CMake source build fetches it otherwise). SKSE::InitInfo::logLevel is REX::ELogLevel. Public types use REX::TEnum, TEnumSet and TSingleton; Enum, EnumSet and Singleton are only deprecated upstream types. REL::Version is an alias of VersionBase<VersionPackInfo>. D3DXMatrix is removed (TransformClipSpacePlanes takes D3DMATRIX*). REX/REX/Setting.h and TSettingStore are removed, ISettingStore::Register is Add, TSetting loses its Store parameter, setting formatters, REX::JSON::F32 and the sec_t, key_t and path_t aliases are removed, and REX::JSON uses glaze. CMake REX_OPTION_* options become COMMONLIB_* (defines COMMONLIB_OPTION_*; vcpkg features ini, json and toml) and xmake rex_* become commonlib_*. fmt, nlohmann-json, simpleini and toml11 are no longer default dependencies, and spdlog formats with std::format.
* The upstream sync renames or retypes virtual functions on Actor, Character, ActorState, IMovementState (DoGetMovementRotation moves to slot 07), ActionInput and TESActionData (GetSourceSequencer is GetAnimationSequencer), BSTaskletManager (`DestroyTaskGroupData` takes BSTaskletGroupData*) and BSTaskletGroupData. Actor::UpdateWeaponAbility is removed and Actor::RefreshEquippedActorValueCharge takes non-const TESForm and ExtraDataList pointers. IMessageBoxCallback::Run is now operator(); IOManager derives from BSTaskManager and loses ResubmitTask and its old members; BSSemaphoreBase has no default constructor; BSTaskletGroupData members move to BSWin32TaskletGroupData in its own header; members change in BSTask, BSTaskletManager, BSWin32TaskletManager and hkbVariableBindingSet, whose BindingMode is removed; IMenu::depthPriority, MessageBoxData::warningType and menuDepth and the MessageBoxMenu::Create arguments are enum types; BSSoundHandle::SetPosition takes const NiPoint3&; TESWaterReflections::Dtor is removed; and IMenu.h no longer includes Setting.h. Update overrides, callers and includes.
* **re:** MovementControllerAI::Unk_09 returns bool; it, the MovementArbiter virtuals from Kill onward, ActorMagicCaster::Update, save entry Read and, in builds with both VR and SE, the BSSystemUtility virtuals are not virtual in cross-VR builds. BSSystemUtility::Unk_11 and Unk_12 and the BSWin32SystemUtility::Unk_12 override are removed from SE-only and VR-only builds. ThirdPersonState::UpdateTranslation is removed, and MovementAgent::FinishLoadGame and ActorPackageData::Unk_09 move to derived classes. Builds mixing AE with SE or VR no longer derive LooseFileStream from Stream or LooseFileStreamBase (use AsStream, GetFileData and GetRuntimeData), AE-only builds change the LooseFileStream layout and size, and CCallback declares its virtual destructor only in AE-only builds. Update overrides and callers.
* **refr:** BSPathing::GetPathingDoorFromCollision takes hkpCollidable* instead of NiAVObject*; update overrides and callers.
* **re:** Virtual functions are named or retyped on TESObjectREFR (slots 0x75, 0x78 and UnequipItem, which gains a count and an extra list), Actor (slot 0xA2 is FreeRequestedModels, DetachCharController and RemoveCharController return bool, CalcUnarmedDamage returns std::int32_t), ActorState (slot 0x15 is SetWeaponMagicDrawn and returns bool), the IMovement interfaces, MovementControllerAI, MovementControllerNPC, BSPathingDoor, PathingDoor, BSPathSmootherPOVSearch, BGSQueuedTerrainUpdate (now abstract), BSNavmeshInfoMap::IRecursiveVisitor, BSPathingLockData, PathingLockData, CombatSearchLockData, IProcedureTreeExecState and IAnimationSetCallbackFunctor. Members or bases change in AStarNode, BSNavmeshSearch (now derives AStarSearch), CombatNavmeshSearch, CombatSearchLockData, BGSQueuedTerrainUpdate, BSNavmesh (coverArray is coverTriangles and BSNavmeshCoverEdge is removed), HighProcessData (Data190 is removed), TESObjectCELL, MovementControllerAI, MovementControllerNPC and PathingDoor; the VR size of BookMenu changes; UserEventEnabled and its header are renamed UserEventEnabledEvent; Actor::CanNavigateToPosition and UpdateNavPos take a non-const end position; and Pathing cell maps and lock are reached through accessors in cross-runtime builds, with unkVrB8 removed. Update overrides, callers and member references and rebuild.
* **re:** Signatures change for PopulateGraphProjectsToLoad on TESObjectREFR and Actor; Actor::ModCrimeGoldValue (returns std::int32_t), InitiateDialogue (returns bool) and WornArmorChanged; ReceiveValuesFromRootMaterial on BSLightingShaderMaterialBase and subclasses; DoGetSpeakerBias; FinishAccumulating on the accumulators; NiProperty::Update; BSInputDeviceManager::ReinitializeMouse and the mouse device Reinitialize (take bool); CombatAimController and CombatProjectileAimController::CanFireNow; hkbGenerator Generate and UpdateSync; and hkpShape::CastRayImpl, hkpPhantom::IsOverlappingCollidableAdded and hkpConstraintData::IsValid (return hkBool, as does hkpShape::CastRayFunc). hkLocalFrame gains virtuals and changes GetName and GetParentFrame, and hkSimpleLocalFrame reorders and retypes parentFrame and group. Update overrides and callers.
* UI, FirstPersonState (GetRuntimeData() replaces the SE and AE accessors), BSOpenVRControllerDevice (swipe is replaced), BSInputDeviceManager, NiGeometryData, NiParticlesData, BSOrderedNode, BSMultiIndexTriShape, BSTempEffectSimpleDecal, PlayerControls, UI3DSceneManager, Main, BSShaderManager::State, BSMultiBoundRoom, BSPortalSharedNode, NiBillboardNode, NiSwitchNode, BSCubeMapCamera, BSStripPSysData, BSGrassShaderProperty, BSAudioManagerThread, JobThread, ServingThread, BSLeafAnimNode, BSTreeNode, BSParticleSystemManager, BSTempNodeManager, WorldSpaceMenu, MenuCursor and save thread members move behind accessors, change type or move. UI3DSceneManager AttachChild and DetachChild take a VR list flag; Thread::pad54 is rejectRequests, the cross-runtime request queue uses GetRequestQueue() and Request::unk0C is type. Members are removed or retyped, or sizes change, in the hkb binding and character setup classes, several Havok shapes and constraint info, BSStream, BSTasklet, several extra data and callback classes, the rigid body controller classes, BSWin32KeyboardDevice (GetCapsLockOn) and map cursor positions (now float); bhkSimpleShapePhantom (use GetPhantom) and HeightFieldWeldingTasklet change base. BGSDefaultObjectManager::objectInit exists only in SE-only and VR-only builds, kHelpSwitchTarget is removed, some DefaultObject values change and cross-VR BSParabolicCullingProcess::lightCamera uses GetRuntimeData(). Update member access and rebuild.
* **combat:** CombatBehaviorSearchLocation::unk10, unk1C and space20 are replaced by searchLocation (BGSWorldLocation). CombatBehaviorFlyingAttack::unk18 is targetPosition, CombatBehaviorLand and LandNearby unk10 is maxDistance, and CombatManager::unk30 to unk40 are coverLocationMap, targetLocationMap and debugData. Members of CombatTargetLocation, CombatTargetLocationSearch and CombatTargetLocationSearchResult are renamed or retyped, and CombatAimController now derives CombatAimControllerBase. Update member references and rebuild.
* **havok:** BGSAcousticSpaceListener replaces Entry, numBuckets, entries, pad1C and unk28 with deferExits and pendingExits, BSAnimationUpdateData::unk2D is renamed useHavokJobQueue, and bhkWorld::unkC530 and unkC5A0 are now stepListeners (BSTArray<bhkIWorldStepListener*>) and stepListenerLock. Update member references and rebuild.
* RE::BGSTerrainBlock is removed; use RE::BGSTerrainChunk, which is 0x28 bytes. node, land, water, loaded, unk23 and unk24 are now terrainNode, landMesh, waterNode, doneLoading, prepared and pad24, and unk28 to unk83 are removed. landMesh is NiPointer<BSGeometry>, waterNode and chunk are NiPointer, and BGSTerrainNode layers use BGSTerrainChunk and BGSDistantObjectBlock, replacing BGSObjectBlock. Update references and casts.
* **menu:** Base classes, member offsets or sizes are corrected for DialogueMenu, StatsMenu, MainMenu, ContainerMenu, InventoryMenu, MagicMenu and CraftingMenu, which no longer derives MenuEventHandler in cross-VR builds (use AsMenuEventHandler). StatsMenu and RaceSexMenu GetRuntimeData() return pointers that are null on VR (use GetVRRuntimeData); MainMenu::AsGFxFunctionHandler() returns the base on flat and null on VR; DialogueMenu::AsHudModeChangeEventSink() is null on flat. LockpickingMenu members after damagePickAngle move to GetRuntimeData2() and AE1799_RUNTIME_DATA changes; MistMenu colors and flags move to GetAmbientColors() and GetFlagData() and VR unk150 is removed; RaceSexMenu::pad19F is unk19F and its VR flag members change; JournalMenu::unkE0 leaves RUNTIME_DATA; and the VR sizes of FaderMenu and JournalMenu grow. Update accessors and rebuild.
* **water:** BGSWaterUpdateI::body is removed and sizeof(BGSWaterUpdateI) is 0x40; read body from bhkPlaceableWater or bhkWaterfall. sizeof(bshkAutoWater) is 0x170.
* **re:** Console members change and GetRuntimeData2() is removed; AttackBlockHandler runtime data is split into three accessors and AttackType is 32-bit with new values; BSMemStorage members are replaced; the save and load storage wrappers derive BSStorage and handle readers take LoadStorageWrapper*; Renderer, RendererData and CameraStateData layouts and VR input context counts change; RenderTargetManager::GetDepthStencilTargetData() and cross-VR renderTargetData give way to indexed property accessors; AE_ONLY_POINTER_ACCESSOR_VERSIONED now addresses inline data; cross-VR ActivateHandler and TogglePOVHandler members move behind GetRuntimeData(); PlayerCharacter::GetInfoRuntimeData and GetPlayerRuntimeData are SE and AE only; and TES::AE_RUNTIME_DATA, BGSSaveLoadManager::unk2B0 to unk2B2, LookHandler, bhkWorld and VR BSShaderAccumulator unknown members change. Update code and rebuild.
* **re:** In hkpConvexShape, slot 0D is now GetFirstVertexImpl, Unk_0E, Unk_0F and Unk_10 are GetSupportingVertexImpl, ConvertVertexIdsToVerticesImpl and WeldContactPointImpl (returning std::int32_t), and GetCentreImpl moves to slot 11, all with new const or parameter signatures. hkConstraintCinfo::CreateConstraintData takes the constraint data and a parameter pointer. Update overrides and callers.
* **havok:** hkpBroadPhase::CalcAabbCache1 takes const hkArrayBase<hkpCollidable*>& and CalcAabbCache2 takes const hkAabb&. Swap the parameter types in overrides and direct calls and rebuild.
* **re:** In affected builds BeamProjectile, ChainExplosion, BSQueuedResourceCollectionBase and CalibrationOptionMenu no longer derive their secondary bases; use the As* and runtime data accessors. hkbSynchronizedAnimationScene (size 0x10) is now the base of hkbDefaultSynchronizedScene. BeamProjectile unk238 is a bool followed by padding. BSQueuedResourceCollectionBase is abstract with new pure Unk_15 to Unk_17 and no longer has queue, which with Unk_18 belongs to the new BSQueuedResourceCollection template that TESQueuedHandles derives; Unk_17 now returns std::uint32_t. Update overrides and member access and rebuild.
* **interface:** Builds that include AE no longer declare InterfaceStrings members after modManagerMenu, sizeof changes in non-VR builds and AE_RUNTIME_DATA members are reordered. Use the runtime data accessors: GetAERuntimeData() describes 1.6.1130 and later, and GetAE640RuntimeData() serves 1.6.640 up to 1.6.1130.
* **bsscript:** BSScript::Object::GetOwningStack returns Stack* instead of BSTSmartPointer<Stack>, and LockPendingReset returns the previous owningStack value instead of void.
* **bsscript:** BSScript::UnlinkedTypes::CountInstructionInfo::opcode is removed, argCount, argIndex, localBits and memberBits move to the engine offsets, the size is 0x20 and argCount excludes the jump target. InstructionStream::ForEachInstruction now passes only the argument count as the info value of InstructionFunctor::VisitInstruction. Update code that reads these values and rebuild.
* **combat:** sizeof(CombatBehaviorFallback) changes from 0x8 to 0x18 with the new timer08 and timer10 members; rebuild plugins that embed, derive from or allocate it.
* The BSPointerHandleManager::IsValid wrapper is removed because its relocation ids pointed to an unrelated function; remove calls to it.
* **re:** AnimationObjects::animationObjects is now BSTArray<AnimationObject> instead of an array of smart pointers; update code to access the entries as values.
* **RE:** HandlePolicy::unk08, unk10 and unk40 are now lock (BSSpinLock), handleRefCounts and promotionRequests, with new types.
* **BSBatchRenderer:** BSBatchRenderer::alphaGroup, unk0F8 and unk100 are removed because VR stores them 0x18 later. Use GetAlphaGroup() instead of alphaGroup.
* **RE:** CombatNavmeshSearch no longer derives from BSNavmeshSearch and its size changes from 0x1D8 to 0x1E8. pad08 is split into named members; replace any use of the base class or of pad08.
* **menu:** sizeof(WorldSpaceMenu) in cross VR builds changes from 0x40 to 0x58, and WSActivateRollover from 0x58 to 0x70, and the added virtuals move to slots 0B-0D. Rebuild, and rebuild any subclass.
* **tasklet:** BSTaskletManager::DestroyTaskGroupData takes
BSTaskletGroupData* instead of BSTaskletData*.

Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01LPZxBTZAG1KzmpP4rHkQqS
* **actor:** DoGetMovementRotation returns void.

Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01LPZxBTZAG1KzmpP4rHkQqS
* the upstream sync renames or retypes virtual functions
on Actor, ActorState, IMovementState, ActionInput, BSTaskletManager and
BSTaskletGroupData; IMessageBoxCallback::Run is now operator();
IOManager derives from BSTaskManager; BSTask, BSTaskletGroupData,
BSWin32TaskletManager and hkbVariableBindingSet members change;
IMenu::depthPriority and MessageBoxData::warningType and menuDepth are
enum types; BSSoundHandle::SetPosition takes const NiPoint3&;
TESWaterReflections::Dtor is removed.

Co-Authored-By: Claude Sonnet 5.5 <noreply@anthropic.com>
Claude-Session: https://claude.ai/code/session_01LPZxBTZAG1KzmpP4rHkQqS

### Features

* `TESRegion::UsesWeather` ([5b249c9](https://github.com/alandtse/CommonLibSSE-NG/commit/5b249c92471100a5838b37bc4204dff491f9c25d))
* add `TESQuest::SetStage` ([3d42bfd](https://github.com/alandtse/CommonLibSSE-NG/commit/3d42bfdd72d23495557333e7fd818949c18d7c86))
* add `TESQuestStage::GetStageItem` ([b15e004](https://github.com/alandtse/CommonLibSSE-NG/commit/b15e0044d5cf73bd8f9a25789aa4bdd23c915213))
* add CFilter flag ([6801c1f](https://github.com/alandtse/CommonLibSSE-NG/commit/6801c1f677b05f691d297aa8c02e3e1fbf6f995d))
* add CombatUtilities::CheckStraightPath ([24bbd41](https://github.com/alandtse/CommonLibSSE-NG/commit/24bbd4186d8cd47d2755ea93704654aacbee32dd))
* add hkbVariableBindingSet ([bf527c1](https://github.com/alandtse/CommonLibSSE-NG/commit/bf527c1e8dd9f67ec68abb47c89df9dc55287e70))
* add hkbVariableValueSet ([f67df97](https://github.com/alandtse/CommonLibSSE-NG/commit/f67df97e1e45099a51fcd66a47c97b0ca45c71b6))
* add more RE ([5db540e](https://github.com/alandtse/CommonLibSSE-NG/commit/5db540e9ce51a7b4f6176683e1e0717f46537796))
* add SE IDs for GetStageItem, SetStage ([c0d682e](https://github.com/alandtse/CommonLibSSE-NG/commit/c0d682e20551958a4175601d5277aa33e284e453))
* add SubtitleManager::AddSubtitle, RemoveSubtitle and Actor::UpdateVoiceTimer ([#569](https://github.com/alandtse/CommonLibSSE-NG/issues/569)) ([db65227](https://github.com/alandtse/CommonLibSSE-NG/commit/db65227a3a3dc60431e919e5d282ee0b4ed3d729))
* **bsscript:** add LinkContext and FinishLinking ([#558](https://github.com/alandtse/CommonLibSSE-NG/issues/558)) ([3b895f2](https://github.com/alandtse/CommonLibSSE-NG/commit/3b895f260c90c07f0c19b793343a20b7d7490eda))
* **combat:** add behavior node layouts ([#576](https://github.com/alandtse/CommonLibSSE-NG/issues/576)) ([f25a891](https://github.com/alandtse/CommonLibSSE-NG/commit/f25a89185a6c3e8ebb78b5ab1e28f4cdbcac28bc)), closes [alandtse/skyrim_vr_address_library#379](https://github.com/alandtse/skyrim_vr_address_library/issues/379)
* **combat:** add pathing and cover layouts ([#580](https://github.com/alandtse/CommonLibSSE-NG/issues/580)) ([5719c9f](https://github.com/alandtse/CommonLibSSE-NG/commit/5719c9fcfc98a503590f95cce2471fcfa75ec6ff)), closes [#576](https://github.com/alandtse/CommonLibSSE-NG/issues/576) [alandtse/skyrim_vr_address_library#379](https://github.com/alandtse/skyrim_vr_address_library/issues/379)
* **events:** add the Amiibo event sources ([#585](https://github.com/alandtse/CommonLibSSE-NG/issues/585)) ([6fa50b5](https://github.com/alandtse/CommonLibSSE-NG/commit/6fa50b537f50e12760feeb0527a451f8076d2131))
* finish SynchronizedMap and related ([4e2afb2](https://github.com/alandtse/CommonLibSSE-NG/commit/4e2afb219dfddc2a7a91fbb1fbe1b2ffc24467ad))
* **havok:** add job queue and step listeners ([#593](https://github.com/alandtse/CommonLibSSE-NG/issues/593)) ([ef7a648](https://github.com/alandtse/CommonLibSSE-NG/commit/ef7a648b1411eaf786d2b1b180037b74f6b7de02))
* **menu:** add the AE store menus ([#587](https://github.com/alandtse/CommonLibSSE-NG/issues/587)) ([3211f0a](https://github.com/alandtse/CommonLibSSE-NG/commit/3211f0a8feb61ddf3bf7ac379657c6fa45f2112e))
* **menu:** add the VR world space menus ([#584](https://github.com/alandtse/CommonLibSSE-NG/issues/584)) ([cd87fce](https://github.com/alandtse/CommonLibSSE-NG/commit/cd87fce66e5772579a122e7e48a7919e047899a8))
* misc stuff ([6d152ae](https://github.com/alandtse/CommonLibSSE-NG/commit/6d152aec3c74954e563eada34e66c8dde1661b8d))
* more misc RE ([7e59442](https://github.com/alandtse/CommonLibSSE-NG/commit/7e5944242216096d0f651c1091058b7725e80677))
* **navmesh:** add NavMeshObstacleManager ([#564](https://github.com/alandtse/CommonLibSSE-NG/issues/564)) ([2a9d891](https://github.com/alandtse/CommonLibSSE-NG/commit/2a9d891b664da7f4db668a5521741e5d8c6dc66b)), closes [alandtse/skyrim_vr_address_library#380](https://github.com/alandtse/skyrim_vr_address_library/issues/380)
* RE CombatBehaviorTreeCreateContextNode and related ([682223d](https://github.com/alandtse/CommonLibSSE-NG/commit/682223dcccaad048ed8e7e2c4d19805ec37a2efb))
* **re:** add actor, AI and form functions ([#565](https://github.com/alandtse/CommonLibSSE-NG/issues/565)) ([0d4f45c](https://github.com/alandtse/CommonLibSSE-NG/commit/0d4f45c981b8c184080f615a015dcf292ba53431))
* **sky:** add the SkySound class ([#594](https://github.com/alandtse/CommonLibSSE-NG/issues/594)) ([041f379](https://github.com/alandtse/CommonLibSSE-NG/commit/041f379fd3b2a645d3d68b5c387ef5cd713b4f56)), closes [alandtse/skyrim_vr_address_library#384](https://github.com/alandtse/skyrim_vr_address_library/issues/384)
* update commonlib-shared ([900dbe3](https://github.com/alandtse/CommonLibSSE-NG/commit/900dbe3f7f80816a0c30041f0bac24a6cf68deea))

### Bug Fixes

* Actor::RefreshEquippedActorValueCharge switched IDs ([870c3cc](https://github.com/alandtse/CommonLibSSE-NG/commit/870c3cc8a807afb24553373b26c710b513de4f4d))
* **actor:** add Unk_D1 pointer argument ([b5a3350](https://github.com/alandtse/CommonLibSSE-NG/commit/b5a33501ba2fce7166cf2977894f66bf21835f16))
* **actor:** match PlayerCharacter overrides ([c55b8d0](https://github.com/alandtse/CommonLibSSE-NG/commit/c55b8d0ce69d9b783c1efdb8080b0b7f6811b69a))
* **actor:** return void from movement rotation ([abd56b3](https://github.com/alandtse/CommonLibSSE-NG/commit/abd56b3994ce6a5c96be016729320da992dcbfca))
* **actor:** type return of five Actor virtuals ([fe215e5](https://github.com/alandtse/CommonLibSSE-NG/commit/fe215e57b78b8314c8a8e1bd394db01db5c31943))
* AIProcess::ClearFurniture args ([c7bebfd](https://github.com/alandtse/CommonLibSSE-NG/commit/c7bebfd82892a31018d54db921fbb8c6b9b2d7b5))
* **BSBatchRenderer:** correct VR layout ([#557](https://github.com/alandtse/CommonLibSSE-NG/issues/557)) ([93b56db](https://github.com/alandtse/CommonLibSSE-NG/commit/93b56db2df7b8e347fd0db7dcff453dd2ad1a62c)), closes [#461](https://github.com/alandtse/CommonLibSSE-NG/issues/461)
* BSCubeMapCamera and TESWaterReflections dtors ([13114dd](https://github.com/alandtse/CommonLibSSE-NG/commit/13114dd22ec48ebe9120bd824c1c12b16e3079c1))
* **bsscript:** keep object stack and variables ([#578](https://github.com/alandtse/CommonLibSSE-NG/issues/578)) ([1ccfe79](https://github.com/alandtse/CommonLibSSE-NG/commit/1ccfe79ecc680e1bc51fac8efab5de8c00eca453)), closes [#556](https://github.com/alandtse/CommonLibSSE-NG/issues/556)
* **bsscript:** match engine instruction counter ([#577](https://github.com/alandtse/CommonLibSSE-NG/issues/577)) ([7dbe27f](https://github.com/alandtse/CommonLibSSE-NG/commit/7dbe27fea42d318090e82c43826fdcc63eaf3585)), closes [#549](https://github.com/alandtse/CommonLibSSE-NG/issues/549)
* correct runtime data layouts ([#595](https://github.com/alandtse/CommonLibSSE-NG/issues/595)) ([b5eda39](https://github.com/alandtse/CommonLibSSE-NG/commit/b5eda3956473ce2984e2622b940fe6f15abf376e)), closes [alandtse/skyrim_vr_address_library#379](https://github.com/alandtse/skyrim_vr_address_library/issues/379)
* correct wrong relocation ids ([#575](https://github.com/alandtse/CommonLibSSE-NG/issues/575)) ([70c45f9](https://github.com/alandtse/CommonLibSSE-NG/commit/70c45f9d840de75fe50dcd99fffa892c87851dc8))
* **faction:** drop return of void call ([8f48a5f](https://github.com/alandtse/CommonLibSSE-NG/commit/8f48a5f8e465b3ce32a5883555653864d5136c61))
* **havok:** guard size of null hkStringPtr ([4a70b08](https://github.com/alandtse/CommonLibSSE-NG/commit/4a70b088d156afa45fe233ede6305f61f625f5ae))
* **havok:** swap CalcAabbCache parameters ([#597](https://github.com/alandtse/CommonLibSSE-NG/issues/597)) ([5b8d950](https://github.com/alandtse/CommonLibSSE-NG/commit/5b8d95068a861f2d4d77858e9fb20a6694e02a6a))
* **interface:** correct AE interface strings ([#586](https://github.com/alandtse/CommonLibSSE-NG/issues/586)) ([6061c9c](https://github.com/alandtse/CommonLibSSE-NG/commit/6061c9c49b87469fe0ee9a7ae871c134081d0e34))
* **menu:** align cross VR WorldSpaceMenu ([#598](https://github.com/alandtse/CommonLibSSE-NG/issues/598)) ([ec8340a](https://github.com/alandtse/CommonLibSSE-NG/commit/ec8340aa0c04a1c52baf516f621db555feadac0d)), closes [#583](https://github.com/alandtse/CommonLibSSE-NG/issues/583) [#584](https://github.com/alandtse/CommonLibSSE-NG/issues/584)
* **menu:** correct menu class layouts ([#583](https://github.com/alandtse/CommonLibSSE-NG/issues/583)) ([2febd57](https://github.com/alandtse/CommonLibSSE-NG/commit/2febd57eee5cc13ad5984ab65be3c5732bcc043b))
* misc fixes ([9ddd551](https://github.com/alandtse/CommonLibSSE-NG/commit/9ddd5515a2f107841bcec8ce6d4419ce4953a8f5))
* misc ID fixes ([cbaa503](https://github.com/alandtse/CommonLibSSE-NG/commit/cbaa503cd0e56b61e2e670d4072fe8d1e8705c7b))
* PlayerCharacter and related vtables ([24e253b](https://github.com/alandtse/CommonLibSSE-NG/commit/24e253b3f57c5bc46ac8f204b87dcf9185fb8b04))
* **prebuilt:** accept newer MSVC toolsets ([#596](https://github.com/alandtse/CommonLibSSE-NG/issues/596)) ([471f447](https://github.com/alandtse/CommonLibSSE-NG/commit/471f447cbc8f30ff20d857f44c1c8437ef2d362c)), closes [#216](https://github.com/alandtse/CommonLibSSE-NG/issues/216) [#216](https://github.com/alandtse/CommonLibSSE-NG/issues/216) [#570](https://github.com/alandtse/CommonLibSSE-NG/issues/570)
* **re:** correct engine virtual signatures ([#574](https://github.com/alandtse/CommonLibSSE-NG/issues/574)) ([696a6b1](https://github.com/alandtse/CommonLibSSE-NG/commit/696a6b1f3fb7ccd733f9784e0b944793af1c1059))
* **re:** correct Havok virtual signatures ([#573](https://github.com/alandtse/CommonLibSSE-NG/issues/573)) ([7eb2cbb](https://github.com/alandtse/CommonLibSSE-NG/commit/7eb2cbb0b69c559a3523216eb4454853967b4e14))
* **re:** correct overrides and anim array type ([#572](https://github.com/alandtse/CommonLibSSE-NG/issues/572)) ([a9bae31](https://github.com/alandtse/CommonLibSSE-NG/commit/a9bae317a563760fdd7226fd5cd9888b54bff443))
* **re:** correct runtime accessor offsets ([#591](https://github.com/alandtse/CommonLibSSE-NG/issues/591)) ([44774e4](https://github.com/alandtse/CommonLibSSE-NG/commit/44774e47324d20bde1795a2796f925979bb01290))
* **re:** correct runtime base class offsets ([#590](https://github.com/alandtse/CommonLibSSE-NG/issues/590)) ([fd604f9](https://github.com/alandtse/CommonLibSSE-NG/commit/fd604f9fbc008fbefb24387eccc0793c00a18f5f))
* **re:** correct wrong virtual declarations ([#589](https://github.com/alandtse/CommonLibSSE-NG/issues/589)) ([4e7dcfa](https://github.com/alandtse/CommonLibSSE-NG/commit/4e7dcfa8b5e264c5d00b2a56f80b248a078850e5))
* **RE:** fix CombatNavmeshSearch base and layout ([#555](https://github.com/alandtse/CommonLibSSE-NG/issues/555)) ([b1cc599](https://github.com/alandtse/CommonLibSSE-NG/commit/b1cc599cd1e69b6516ea85244f75603c506692a8)), closes [#565](https://github.com/alandtse/CommonLibSSE-NG/issues/565)
* **re:** fix SendHUDMessage and TESActionData ([dde0faf](https://github.com/alandtse/CommonLibSSE-NG/commit/dde0faf93c4d3b3d6dc35331db9fbf98f9cf0a3f))
* **refr:** correct slot comments and door arg ([#588](https://github.com/alandtse/CommonLibSSE-NG/issues/588)) ([33526aa](https://github.com/alandtse/CommonLibSSE-NG/commit/33526aa99c32a8f53298214c0b35012fcb8915c9))
* Renderer::RequestWindowResize and TES::GetWaterHeight 1.7.99+ IDs ([b8ee261](https://github.com/alandtse/CommonLibSSE-NG/commit/b8ee261d45ffd7055b5c5587bac0c7474b1b2e01))
* **RE:** type HandlePolicy lock and request map ([#560](https://github.com/alandtse/CommonLibSSE-NG/issues/560)) ([f59ce7d](https://github.com/alandtse/CommonLibSSE-NG/commit/f59ce7d37b50ff182bfc6d337a9afe832b0a1c89))
* **sync:** add VR IDs and fix build issues ([3382fa8](https://github.com/alandtse/CommonLibSSE-NG/commit/3382fa85f3192037566cde0f642e76e542c6614c))
* **tasklet:** destroy group data, not a task ([a597492](https://github.com/alandtse/CommonLibSSE-NG/commit/a597492ceb83b0dca9c8083c16ab9d85e7514a92))
* undef makros ([adc13b4](https://github.com/alandtse/CommonLibSSE-NG/commit/adc13b40f1514fe72dc3b8f388ba69a3ec554f73))
* **water:** correct water collision layouts ([#582](https://github.com/alandtse/CommonLibSSE-NG/issues/582)) ([cd6fe3f](https://github.com/alandtse/CommonLibSSE-NG/commit/cd6fe3fbd5e3ed18fdfa0368413ad56480ae39b4))

### Miscellaneous Chores

* flag breaking upstream sync ([db2f5e4](https://github.com/alandtse/CommonLibSSE-NG/commit/db2f5e4b9dabcbb858eb1e368307c4788f5841a6))
* sync powerof3/CommonLibSSE dev ([#566](https://github.com/alandtse/CommonLibSSE-NG/issues/566)) ([3850cf2](https://github.com/alandtse/CommonLibSSE-NG/commit/3850cf24979a4d11b84528ea6894aff5e419cf62))

### Code Refactoring

* adopt REX from commonlib-shared ([#563](https://github.com/alandtse/CommonLibSSE-NG/issues/563)) ([42593f2](https://github.com/alandtse/CommonLibSSE-NG/commit/42593f2e0dfedc5497f46ffcf7e93dea3650a55d))
* replace BGSTerrainBlock with chunk ([#571](https://github.com/alandtse/CommonLibSSE-NG/issues/571)) ([364efd9](https://github.com/alandtse/CommonLibSSE-NG/commit/364efd9023cdbd5a51246fafdd0de4a5c8a04a2a)), closes [#565](https://github.com/alandtse/CommonLibSSE-NG/issues/565) [#563](https://github.com/alandtse/CommonLibSSE-NG/issues/563)

## [16.13.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.12.0...v16.13.0) (2026-11-27)

### Features

* **bsscript:** concrete Object ([#556](https://github.com/alandtse/CommonLibSSE-NG/issues/556)) ([278416a](https://github.com/alandtse/CommonLibSSE-NG/commit/278416a087ae709f74b15d9c0046b31a73c0cb99))
* **unlinkedtypes:** concrete InstructionStream ([#549](https://github.com/alandtse/CommonLibSSE-NG/issues/549)) ([b33bd4b](https://github.com/alandtse/CommonLibSSE-NG/commit/b33bd4b5687360f9c8ed6f6c09951b6f4b050ff1))

## [16.12.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.11.2...v16.12.0) (2026-11-24)

### Features

* **stack:** concrete Stack ([#550](https://github.com/alandtse/CommonLibSSE-NG/issues/550)) ([d825e83](https://github.com/alandtse/CommonLibSSE-NG/commit/d825e83205c4b48493ee10f72468a408bfc0a938))

## [16.11.2](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.11.1...v16.11.2) (2026-11-24)

### Bug Fixes

* **array:** scrap array failing to move allocator ([#561](https://github.com/alandtse/CommonLibSSE-NG/issues/561)) ([d7e8a7b](https://github.com/alandtse/CommonLibSSE-NG/commit/d7e8a7be3ce52e839e09c6a592895126684bd37d))
* **string:** hash BSFixedString pointer directly ([#559](https://github.com/alandtse/CommonLibSSE-NG/issues/559)) ([5e23be1](https://github.com/alandtse/CommonLibSSE-NG/commit/5e23be11560a05a6f83e8d5c9d01e5bdb4838e5e))

## [16.11.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.11.0...v16.11.1) (2026-11-22)

### Bug Fixes

* **RE:** name AIProcess package object handles ([#551](https://github.com/alandtse/CommonLibSSE-NG/issues/551)) ([20da75e](https://github.com/alandtse/CommonLibSSE-NG/commit/20da75e6ed8d84d50f17de88fe0d513e3f803979))

## [16.11.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.10.0...v16.11.0) (2026-11-22)

### Features

* **bsscript:** add signature matching ([#548](https://github.com/alandtse/CommonLibSSE-NG/issues/548)) ([f0ed2fb](https://github.com/alandtse/CommonLibSSE-NG/commit/f0ed2fb03274e3a0f0b9d63160820b53ae4b56a4))
* concrete BSBitWriter ([#545](https://github.com/alandtse/CommonLibSSE-NG/issues/545)) ([f5f5552](https://github.com/alandtse/CommonLibSSE-NG/commit/f5f55529be4b509f27867274e45c99a16cb737e6))
* concrete StackFrame ([#543](https://github.com/alandtse/CommonLibSSE-NG/issues/543)) ([f168207](https://github.com/alandtse/CommonLibSSE-NG/commit/f16820751feb57648c3c32694d469d0c20819655))
* RE of IVirtualMachine ([#544](https://github.com/alandtse/CommonLibSSE-NG/issues/544)) ([65102c4](https://github.com/alandtse/CommonLibSSE-NG/commit/65102c4944a928a47e0e071e4642e5b986272869))
* **refcount:** add ref count access ([#546](https://github.com/alandtse/CommonLibSSE-NG/issues/546)) ([1b02f50](https://github.com/alandtse/CommonLibSSE-NG/commit/1b02f50041009aca1b0a09c1e5b405edb3b8ab79))
* **vm:** concrete ObjectTypeInfo ([#541](https://github.com/alandtse/CommonLibSSE-NG/issues/541)) ([7159eff](https://github.com/alandtse/CommonLibSSE-NG/commit/7159effd6176013b0fb22488df6c6b6e737f8702))

### Bug Fixes

* **smallarray:** re-set local on BSTSmallArray ([#547](https://github.com/alandtse/CommonLibSSE-NG/issues/547)) ([1ff62ea](https://github.com/alandtse/CommonLibSSE-NG/commit/1ff62eab44b16cc6bb3d356d2913f500ed1a5e7a))
* **vm:** getFunctionCallInfo signature ([#542](https://github.com/alandtse/CommonLibSSE-NG/issues/542)) ([804dc07](https://github.com/alandtse/CommonLibSSE-NG/commit/804dc07c02eb3411978d23a9267d5e386ab80c75))

## [16.10.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.9.0...v16.10.0) (2026-11-20)

### Features

* movable SimpleArray ([#536](https://github.com/alandtse/CommonLibSSE-NG/issues/536)) ([056103c](https://github.com/alandtse/CommonLibSSE-NG/commit/056103c7c32f51d0e02b79783e2d291a75c9a6fb))
* **vm:** add IForEachScriptObjectFunctor ([#539](https://github.com/alandtse/CommonLibSSE-NG/issues/539)) ([82eb52f](https://github.com/alandtse/CommonLibSSE-NG/commit/82eb52f747400f0b5d25f13cf6476c3db8603e9c))

### Bug Fixes

* **RE:** name GRefCountBaseGC collector members ([#537](https://github.com/alandtse/CommonLibSSE-NG/issues/537)) ([2338eb1](https://github.com/alandtse/CommonLibSSE-NG/commit/2338eb119ce30623be0a60a67f77de6e00abe144)), closes [alandtse/skyrim_vr_address_library#360](https://github.com/alandtse/skyrim_vr_address_library/issues/360)
* **typeinfo:** use Skyrim's type->string conversion ([#538](https://github.com/alandtse/CommonLibSSE-NG/issues/538)) ([eeb7a81](https://github.com/alandtse/CommonLibSSE-NG/commit/eeb7a819d61c1803bab2bff1502315cde7a3623b))

## [16.9.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.8.0...v16.9.0) (2026-11-19)

### Features

* concrete BSTSmallSharedArray ([#518](https://github.com/alandtse/CommonLibSSE-NG/issues/518)) ([e9d098d](https://github.com/alandtse/CommonLibSSE-NG/commit/e9d098d2e093cd7fb931872a87eac82d1d0c6afc))

## [16.8.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.7.0...v16.8.0) (2026-11-18)

### Features

* **combatinventory:** name weapon/ammo arrays ([#529](https://github.com/alandtse/CommonLibSSE-NG/issues/529)) ([21a3dbb](https://github.com/alandtse/CommonLibSSE-NG/commit/21a3dbb0333f69ca238a51614fe213b551b40d9b))
* name and size ExecStateContext ([#531](https://github.com/alandtse/CommonLibSSE-NG/issues/531)) ([0c4b64e](https://github.com/alandtse/CommonLibSSE-NG/commit/0c4b64eddcd5e3cd6eed6fecd594269e2e48ec27))
* **procedure:** name ExecState virtuals ([#527](https://github.com/alandtse/CommonLibSSE-NG/issues/527)) ([1bd09cd](https://github.com/alandtse/CommonLibSSE-NG/commit/1bd09cd094e3ce822ad249d6985cd6a944c4fb5b))

### Bug Fixes

* **havok:** order shape filter virtuals as game ([#535](https://github.com/alandtse/CommonLibSSE-NG/issues/535)) ([d5c9fc9](https://github.com/alandtse/CommonLibSSE-NG/commit/d5c9fc95a5bc1ab6d2135346568895ffabff65e3))
* **processdata:** type furnitureFacing as float ([#528](https://github.com/alandtse/CommonLibSSE-NG/issues/528)) ([b1018a4](https://github.com/alandtse/CommonLibSSE-NG/commit/b1018a4ae47aa9d7ddcadf858b62508f86bc8313))
* **RE:** Havok filters return hkBool ([#532](https://github.com/alandtse/CommonLibSSE-NG/issues/532)) ([ac9cdfc](https://github.com/alandtse/CommonLibSSE-NG/commit/ac9cdfc4dedd9916912517a5461c3e22071fdcc4))

## [16.7.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.6.0...v16.7.0) (2026-11-16)

### Features

* **array:** add element type accessor ([#526](https://github.com/alandtse/CommonLibSSE-NG/issues/526)) ([acf1845](https://github.com/alandtse/CommonLibSSE-NG/commit/acf1845834fc51eac8f35fe2924c2974d688515f))
* BSTHashMap insert_or_assign ([#517](https://github.com/alandtse/CommonLibSSE-NG/issues/517)) ([b1bf5e0](https://github.com/alandtse/CommonLibSSE-NG/commit/b1bf5e0f538d166ca3b3e86a2249c198986498db))
* concrete AttachedScript ([#520](https://github.com/alandtse/CommonLibSSE-NG/issues/520)) ([113b72e](https://github.com/alandtse/CommonLibSSE-NG/commit/113b72eca232f3b6e4cebec032527a77050ccaff))
* name ObjectBindPolicy::ClearAll ([#525](https://github.com/alandtse/CommonLibSSE-NG/issues/525)) ([276e4a8](https://github.com/alandtse/CommonLibSSE-NG/commit/276e4a8e067d1081d4ac3116eb55f375b285b98b))
* RE IVMObjectBindInterface ([#522](https://github.com/alandtse/CommonLibSSE-NG/issues/522)) ([23c434c](https://github.com/alandtse/CommonLibSSE-NG/commit/23c434c2248448ed6310083d8d10d4d987e036d3))
* RE IVMSaveLoadInterface ([#524](https://github.com/alandtse/CommonLibSSE-NG/issues/524)) ([0d306fb](https://github.com/alandtse/CommonLibSSE-NG/commit/0d306fb12e947ca9d4e9209e2145a42c8088aba6))

### Bug Fixes

* **bytecode:** return int from InstructionFunctor ([#519](https://github.com/alandtse/CommonLibSSE-NG/issues/519)) ([58f0440](https://github.com/alandtse/CommonLibSSE-NG/commit/58f044023a8654f09ebcb9424d5543d73df20a33))

## [16.6.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.5.0...v16.6.0) (2026-11-16)

### Features

* add PropertyTypeInfo function getters ([#511](https://github.com/alandtse/CommonLibSSE-NG/issues/511)) ([5587de6](https://github.com/alandtse/CommonLibSSE-NG/commit/5587de62c02dbf941ed6d60011b5179d5c09bf30))
* **BSInputDeviceManager:** add RefreshVRControllerDevices ([#508](https://github.com/alandtse/CommonLibSSE-NG/issues/508)) ([72181a3](https://github.com/alandtse/CommonLibSSE-NG/commit/72181a33d19ea180e7ce8c7cdd6034aa29c3aca6))
* **bytecode:** concrete PackedInstructionStream ([#513](https://github.com/alandtse/CommonLibSSE-NG/issues/513)) ([909517b](https://github.com/alandtse/CommonLibSSE-NG/commit/909517ba2416bc530abf1d2794b319664850e234))

## [16.5.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.4.0...v16.5.0) (2026-11-14)

### Features

* concrete BSScript::ByteCode::Argument ([#509](https://github.com/alandtse/CommonLibSSE-NG/issues/509)) ([bac26f0](https://github.com/alandtse/CommonLibSSE-NG/commit/bac26f054983357e093bea1496ae2891d09e87ac))
* **papyrus:** add concrete AutoProp Get/Set functions ([#507](https://github.com/alandtse/CommonLibSSE-NG/issues/507)) ([b91ba76](https://github.com/alandtse/CommonLibSSE-NG/commit/b91ba76604956a3de9c834887f6d53b7f754420d))
* partial BSScriptObjectBindPolicy RE ([#510](https://github.com/alandtse/CommonLibSSE-NG/issues/510)) ([be1a462](https://github.com/alandtse/CommonLibSSE-NG/commit/be1a462f58ca2a630f548fd5558d7e338241a2b8))
* RE IFunction::Call's final parameter ([#514](https://github.com/alandtse/CommonLibSSE-NG/issues/514)) ([d072ac3](https://github.com/alandtse/CommonLibSSE-NG/commit/d072ac3b56570b40dd062e929ab75f92d61954ee))

### Bug Fixes

* BSTHashMap double-free and edge-boundary insert ([#515](https://github.com/alandtse/CommonLibSSE-NG/issues/515)) ([b26d412](https://github.com/alandtse/CommonLibSSE-NG/commit/b26d412306b239809c2956d2145a2dee9f8d2137))
* **TypeInfo:** invalid array type info ([#512](https://github.com/alandtse/CommonLibSSE-NG/issues/512)) ([1f62c22](https://github.com/alandtse/CommonLibSSE-NG/commit/1f62c224fd143378d92b9398f7949441290d81d9))
* **vr:** correct BSTrackedControllerDevice layout ([#516](https://github.com/alandtse/CommonLibSSE-NG/issues/516)) ([69b895f](https://github.com/alandtse/CommonLibSSE-NG/commit/69b895f89d047d552150d2bc41bc4c1ac3b795ed))

## [16.4.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.3.0...v16.4.0) (2026-11-12)

### Features

* **BSBitReader:** add class ([#504](https://github.com/alandtse/CommonLibSSE-NG/issues/504)) ([9552c81](https://github.com/alandtse/CommonLibSSE-NG/commit/9552c814d78c4ccbc956c60fd8263d1280a40376))
* **BSScript:** RE profiler vfuncs ([#501](https://github.com/alandtse/CommonLibSSE-NG/issues/501)) ([8edac4d](https://github.com/alandtse/CommonLibSSE-NG/commit/8edac4d2cc4f9cc5b449c9be2acdb485e74346d9))
* **BSTMessageQueue:** add concrete implementations ([#500](https://github.com/alandtse/CommonLibSSE-NG/issues/500)) ([ccd373a](https://github.com/alandtse/CommonLibSSE-NG/commit/ccd373aab111f4dec4d8ed123bc003abed0711ad))
* **character:** add SetAnimationDrivenMotion ([#496](https://github.com/alandtse/CommonLibSSE-NG/issues/496)) ([266032b](https://github.com/alandtse/CommonLibSSE-NG/commit/266032b547ccf89902e37e9e035298b888526f4a))
* concrete BSScript Array ([#502](https://github.com/alandtse/CommonLibSSE-NG/issues/502)) ([d4212a0](https://github.com/alandtse/CommonLibSSE-NG/commit/d4212a02ecd924a775eb379f77969d48b3d025e3))

### Bug Fixes

* correct Init and AddImpact return types ([#495](https://github.com/alandtse/CommonLibSSE-NG/issues/495)) ([f123da6](https://github.com/alandtse/CommonLibSSE-NG/commit/f123da61fccfdf9150e1096c1d71b1944d693e2d))
* default ContainerItemExtra healthMult to 1 ([#506](https://github.com/alandtse/CommonLibSSE-NG/issues/506)) ([b413bc2](https://github.com/alandtse/CommonLibSSE-NG/commit/b413bc26d92b8fc53f19cf7c95d720abb1b1a53d))

## [16.3.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.2.0...v16.3.0) (2026-11-11)

### Features

* RE IStackCallbackSaveInterface ([#503](https://github.com/alandtse/CommonLibSSE-NG/issues/503)) ([fa5c96a](https://github.com/alandtse/CommonLibSSE-NG/commit/fa5c96af36069a7d77fb0ec82c257cd4a2f8663d))

## [16.2.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.1.0...v16.2.0) (2026-11-11)

### Features

* **variable:** add IsTruthyValue to BSScript::Variable ([#499](https://github.com/alandtse/CommonLibSSE-NG/issues/499)) ([171d7e3](https://github.com/alandtse/CommonLibSSE-NG/commit/171d7e3bac8337868ec143c5c49249f779ae960c))

### Bug Fixes

* **variable:** compare signed int values ([#498](https://github.com/alandtse/CommonLibSSE-NG/issues/498)) ([acafd4f](https://github.com/alandtse/CommonLibSSE-NG/commit/acafd4ff3ff550af8d250ecbe8d79a6a72a85d85))
* **variable:** null value pointer after Cleanup to prevent double-free ([#497](https://github.com/alandtse/CommonLibSSE-NG/issues/497)) ([700f43e](https://github.com/alandtse/CommonLibSSE-NG/commit/700f43e15e0c54116abf5349771590d792765918))

## [16.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.0.1...v16.1.0) (2026-11-10)

### Features

* **PlayerCharacter:** add waypoint functions ([#494](https://github.com/alandtse/CommonLibSSE-NG/issues/494)) ([066cb90](https://github.com/alandtse/CommonLibSSE-NG/commit/066cb901b4de47907c7e7c0b0042b84c3b77c6cc))

### Bug Fixes

* **weather:** make weather data bytes unsigned ([#493](https://github.com/alandtse/CommonLibSSE-NG/issues/493)) ([1530c51](https://github.com/alandtse/CommonLibSSE-NG/commit/1530c517262c7711008850ec5a1b3be9777a13c4))

## [16.0.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v16.0.0...v16.0.1) (2026-11-08)

### Bug Fixes

* `GMatrix2D::SetInverse` ([4116603](https://github.com/alandtse/CommonLibSSE-NG/commit/41166031f5f1ed3002aba5fd8b3ca1cf0f44d9d3))
* mask the raw ID to the plugin's own bits in `TESDataHandler::LookupForm(ID)` ([76bb517](https://github.com/alandtse/CommonLibSSE-NG/commit/76bb517dc9aa7fb9be1587cb9fa811f4f1af2366))
* prevent crash due to missing keyword editor id ([ed5059e](https://github.com/alandtse/CommonLibSSE-NG/commit/ed5059ee3ca40bb11a3343b8852c9945d3aca53e))

## [16.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v15.7.3...v16.0.0) (2026-11-08)

### ⚠ BREAKING CHANGES

* **PlayerRegionState:** RE::PlayerRegionState::lastKnownWeatherRegion is renamed to currentRegion. Plugins that read this member fail to compile until the name is updated; type (TESRegion*) and offset (0x48) are unchanged.

### Bug Fixes

* **GMatrix2D:** handle self-aliasing args ([#490](https://github.com/alandtse/CommonLibSSE-NG/issues/490)) ([34e9aa7](https://github.com/alandtse/CommonLibSSE-NG/commit/34e9aa74105fc9ec5bdadfa4875eb745209b81cc))
* **PlayerRegionState:** use pointer id on SE/VR ([#486](https://github.com/alandtse/CommonLibSSE-NG/issues/486)) ([4ee5bd0](https://github.com/alandtse/CommonLibSSE-NG/commit/4ee5bd039f18b2cf7fa9a6b5088a5d88bb135237))

### Code Refactoring

* **PlayerRegionState:** rename currentRegion ([#488](https://github.com/alandtse/CommonLibSSE-NG/issues/488)) ([2ff8034](https://github.com/alandtse/CommonLibSSE-NG/commit/2ff803460895041f9a05e1ab192a5512f757e4d2))

## [15.7.3](https://github.com/alandtse/CommonLibSSE-NG/compare/v15.7.2...v15.7.3) (2026-11-07)

### Bug Fixes

* **state:** correct SE and VR frame flag ([#481](https://github.com/alandtse/CommonLibSSE-NG/issues/481)) ([eb172fe](https://github.com/alandtse/CommonLibSSE-NG/commit/eb172fe71c01903388719e8e72445cda37e3e192))
* **vr:** correct RaceSexMenu direct layout ([#483](https://github.com/alandtse/CommonLibSSE-NG/issues/483)) ([eda0c1b](https://github.com/alandtse/CommonLibSSE-NG/commit/eda0c1b7e3b072a396f2eb01770050a152fdab68))

## [15.7.2](https://github.com/alandtse/CommonLibSSE-NG/compare/v15.7.1...v15.7.2) (2026-11-07)

### Bug Fixes

* **havok:** correct hkpMotion gravityFactor offset ([#484](https://github.com/alandtse/CommonLibSSE-NG/issues/484)) ([fe51a85](https://github.com/alandtse/CommonLibSSE-NG/commit/fe51a85708e305d2c1ca1d622140375402be2966))
* **weather:** correct precipitation checks ([#482](https://github.com/alandtse/CommonLibSSE-NG/issues/482)) ([40fb19b](https://github.com/alandtse/CommonLibSSE-NG/commit/40fb19b3da0ad00dd17f4237d0e3a16a3f66cad6))

## [15.7.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v15.7.0...v15.7.1) (2026-11-06)

### Bug Fixes

* drop ctors that emit undefined vtables ([#480](https://github.com/alandtse/CommonLibSSE-NG/issues/480)) ([933da2d](https://github.com/alandtse/CommonLibSSE-NG/commit/933da2d1046e4c0073f402cb6a1ea12681bf2884))

## [15.7.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v15.6.0...v15.7.0) (2026-11-05)

### Features

* add NiLightDimmerController and other Ni classes ([#477](https://github.com/alandtse/CommonLibSSE-NG/issues/477)) ([e77efa5](https://github.com/alandtse/CommonLibSSE-NG/commit/e77efa54c797285fb77e1ee63d5a11c050f71643))
* **LoadedReferenceCollection:** add class ([#478](https://github.com/alandtse/CommonLibSSE-NG/issues/478)) ([a8cfac6](https://github.com/alandtse/CommonLibSSE-NG/commit/a8cfac6675954ac8a99f290953ef00f745612287))
* name RaceSexMenu fields, add ctor overload ([#476](https://github.com/alandtse/CommonLibSSE-NG/issues/476)) ([bd212d9](https://github.com/alandtse/CommonLibSSE-NG/commit/bd212d99c73943f47b581ef356f293471435abdc))

## [15.6.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v15.5.0...v15.6.0) (2026-11-04)

### Features

* **BGSPackageData:** add int, float, selector ([#473](https://github.com/alandtse/CommonLibSSE-NG/issues/473)) ([8edb8b1](https://github.com/alandtse/CommonLibSSE-NG/commit/8edb8b17408b9f2b6cc34f9da006b2a5b3c9e9c9)), closes [#472](https://github.com/alandtse/CommonLibSSE-NG/issues/472)
* **BGSPackageData:** add remaining data classes ([#474](https://github.com/alandtse/CommonLibSSE-NG/issues/474)) ([f5ec557](https://github.com/alandtse/CommonLibSSE-NG/commit/f5ec55742dc568c2406adddda5e9ec141d64d1fe)), closes [#473](https://github.com/alandtse/CommonLibSSE-NG/issues/473) [#473](https://github.com/alandtse/CommonLibSSE-NG/issues/473)

### Bug Fixes

* **IPackageData:** InitPackage takes a TESForm* ([#472](https://github.com/alandtse/CommonLibSSE-NG/issues/472)) ([0d556e8](https://github.com/alandtse/CommonLibSSE-NG/commit/0d556e8d0988fcd721604de0daeabb641c344cb2))

## [15.5.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v15.4.0...v15.5.0) (2026-11-02)

### Features

* **ai:** add AI world location and travel state ([#471](https://github.com/alandtse/CommonLibSSE-NG/issues/471)) ([91e285c](https://github.com/alandtse/CommonLibSSE-NG/commit/91e285c5ec4f04d8b389f5b1c8ba44ea6733e395))
* **BGSLoadFormData:** add form and ref getters ([#470](https://github.com/alandtse/CommonLibSSE-NG/issues/470)) ([0810e33](https://github.com/alandtse/CommonLibSSE-NG/commit/0810e3304fe75a52ed524fc1bcdfad58b1dcf964))

## [15.4.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v15.3.0...v15.4.0) (2026-10-31)

### Features

* **BSSubIndexTriShape:** add segment count ([#467](https://github.com/alandtse/CommonLibSSE-NG/issues/467)) ([97f09ad](https://github.com/alandtse/CommonLibSSE-NG/commit/97f09adee77b669d3ea2966b607a9a97aff7baf1))

### Bug Fixes

* **TESForm:** resolve raw IDs by master position ([#468](https://github.com/alandtse/CommonLibSSE-NG/issues/468)) ([224fa9c](https://github.com/alandtse/CommonLibSSE-NG/commit/224fa9c18ccc862fe33ba9b2f8b2ff1d89cef324))

## [15.3.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v15.2.0...v15.3.0) (2026-10-30)

### Features

* **TESPackage:** add AI condition return enums ([#464](https://github.com/alandtse/CommonLibSSE-NG/issues/464)) ([dc585f5](https://github.com/alandtse/CommonLibSSE-NG/commit/dc585f51e72b093fd3e33d5dc3808f119c78ede7))

### Bug Fixes

* **trampoline:** fill the branch slot before redirecting ([#465](https://github.com/alandtse/CommonLibSSE-NG/issues/465)) ([9c94e63](https://github.com/alandtse/CommonLibSSE-NG/commit/9c94e631db9d865e3a15014c1fbd31340e84cf7f))
* **vr:** correct IMenu VR layout and target accessor ([#466](https://github.com/alandtse/CommonLibSSE-NG/issues/466)) ([9c04cc7](https://github.com/alandtse/CommonLibSSE-NG/commit/9c04cc7a3e63373d00122cb2396fa7204dd77283))

## [15.2.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v15.1.0...v15.2.0) (2026-10-29)

### Features

* **accumulator:** type VR deferred list ([#462](https://github.com/alandtse/CommonLibSSE-NG/issues/462)) ([e7004bc](https://github.com/alandtse/CommonLibSSE-NG/commit/e7004bc78824fefe04e0ecbfe2baea6807945c67))

### Bug Fixes

* **renderer:** call UpdateCameraData on Renderer ([#463](https://github.com/alandtse/CommonLibSSE-NG/issues/463)) ([c038363](https://github.com/alandtse/CommonLibSSE-NG/commit/c038363fadf3656472888e1b9469dd2244c48816))

## [15.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v15.0.1...v15.1.0) (2026-10-29)

### Features

* add rendering engine accessors ([#460](https://github.com/alandtse/CommonLibSSE-NG/issues/460)) ([69d0495](https://github.com/alandtse/CommonLibSSE-NG/commit/69d0495398960bb665647f55e3c803df3b93328a))

### Bug Fixes

* **BSShaderAccumulator:** correct VR layout ([#461](https://github.com/alandtse/CommonLibSSE-NG/issues/461)) ([d7cb908](https://github.com/alandtse/CommonLibSSE-NG/commit/d7cb90891d6f8230be9c7a0d85901d802fc66b3e))
* **HighActorCuller:** return the static object ([#459](https://github.com/alandtse/CommonLibSSE-NG/issues/459)) ([aef32df](https://github.com/alandtse/CommonLibSSE-NG/commit/aef32dfc4e0655c6a760f48c082ffc915be65fc0))

## [15.0.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v15.0.0...v15.0.1) (2026-10-28)

### Bug Fixes

* **MapMenu:** correct VR runtime tail members ([#458](https://github.com/alandtse/CommonLibSSE-NG/issues/458)) ([5e27d30](https://github.com/alandtse/CommonLibSSE-NG/commit/5e27d30c8d25dafef48c8ebf02269276c5d3a9f1))

## [15.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v14.1.0...v15.0.0) (2026-10-27)

### ⚠ BREAKING CHANGES

* **nicamera:** NiCamera::RUNTIME_DATA_VR no longer has viewFrustumArray, eyeViewportRects, eyeViewMatrices, eyeCullingProcs or unk1C8; they sat at the wrong offsets. Use eyeFrustums, eyePositions and eyeRotations (BSTArray of NiFrustum, NiPoint3 and NiMatrix3, one element per eye) and eyeCount instead: viewFrustumArray[i] becomes eyeFrustums[i], and GetNearPlane() is unchanged. eyeViewportRects, eyeViewMatrices and eyeCullingProcs have no replacement because the game has no such data there; code that read them was reading other memory and must be removed. No caller exists in this repo or in the plugin sources checked.

### Features

* **skse:** add GOG and Epic runtime versions ([#454](https://github.com/alandtse/CommonLibSSE-NG/issues/454)) ([8830570](https://github.com/alandtse/CommonLibSSE-NG/commit/8830570fe56cbcd7da509cbdf10a015450dfc4dd))

### Bug Fixes

* **BGSScene:** type isShuttingDown as bool ([#457](https://github.com/alandtse/CommonLibSSE-NG/issues/457)) ([e387f5f](https://github.com/alandtse/CommonLibSSE-NG/commit/e387f5f861a601e8e7cbacf632f6aad9bcb76ff3))
* **bsresource:** stop releasing the stream twice ([#453](https://github.com/alandtse/CommonLibSSE-NG/issues/453)) ([b8a8cf4](https://github.com/alandtse/CommonLibSSE-NG/commit/b8a8cf4ec3b2287cc84efc210011777b2a546a1f))
* **nicamera:** correct VR eye array layout ([#456](https://github.com/alandtse/CommonLibSSE-NG/issues/456)) ([a776a41](https://github.com/alandtse/CommonLibSSE-NG/commit/a776a410ab09c2e5e29471d08135843e7af252d7))

## [14.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v14.0.1...v14.1.0) (2026-10-27)

### Features

* **cell:** name LOADED_CELL_DATA waterNode ([#452](https://github.com/alandtse/CommonLibSSE-NG/issues/452)) ([fb6cabe](https://github.com/alandtse/CommonLibSSE-NG/commit/fb6cabe088a69958b6dd2b1ca93e241b74409d80))

## [14.0.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v14.0.0...v14.0.1) (2026-10-25)

### Bug Fixes

* **CombatUtilities:** GetAngleToProjectedTarget in 1.7.99+ ([#451](https://github.com/alandtse/CommonLibSSE-NG/issues/451)) ([a3a4bf6](https://github.com/alandtse/CommonLibSSE-NG/commit/a3a4bf69c69cd48ea46bb05899a53c463f2ab111))

## [14.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v13.1.0...v14.0.0) (2026-10-24)

### ⚠ BREAKING CHANGES

* **PlayerInputHandler:** PlayerInputHandler::ProcessMotionGesture and ProcessSixaxis take a PlayerControlsData* and return void. Callers must pass the data pointer; no caller exists in this repo or in the plugin sources checked.
* **PlayerInputHandler:** PlayerInputHandler::Unk_05 and Unk_06 are removed; slots 5 and 6 are ProcessMouseMove and ProcessButton on VR. VR code that called ProcessThumbstick, ProcessMouseMove or ProcessButton through the old indices hit the wrong virtuals and must be rebuilt.
* **bscullingprocess:** BSCullingProcess::AppendNonAccum and its BSGeometryListCullingProcess and BSParabolicCullingProcess overrides take BSGeometry& instead of NiAVObject&; overrides and callers must change the parameter type.

### Features

* **sky:** give SkyStaticRefData its members ([#447](https://github.com/alandtse/CommonLibSSE-NG/issues/447)) ([297e5cd](https://github.com/alandtse/CommonLibSSE-NG/commit/297e5cd0e224ef61d523a94f3b58da05ff911085))

### Bug Fixes

* **bscullingprocess:** type AppendNonAccum arg ([#442](https://github.com/alandtse/CommonLibSSE-NG/issues/442)) ([c1aa3d9](https://github.com/alandtse/CommonLibSSE-NG/commit/c1aa3d9d8f3afed1dc28493b1c7ff820a1deb7d6))
* **PlayerInputHandler:** correct VR vtable slots ([#443](https://github.com/alandtse/CommonLibSSE-NG/issues/443)) ([73e8f8c](https://github.com/alandtse/CommonLibSSE-NG/commit/73e8f8c78ad0c5dffdd2c2bac0bba5094b6b6781))
* **PlayerInputHandler:** type AE gesture slots ([#444](https://github.com/alandtse/CommonLibSSE-NG/issues/444)) ([52d3a8e](https://github.com/alandtse/CommonLibSSE-NG/commit/52d3a8ee803a46916d9f3b8787989340229df9cd))

## [13.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v13.0.0...v13.1.0) (2026-10-19)

### Features

* **ae:** add CreateGrassParams 1.7.99 accessors ([#441](https://github.com/alandtse/CommonLibSSE-NG/issues/441)) ([ade595f](https://github.com/alandtse/CommonLibSSE-NG/commit/ade595f0019b01995f92dc5806cebacbca4edb35))

## [13.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v12.2.0...v13.0.0) (2026-10-18)

### ⚠ BREAKING CHANGES

* **spellslearned:** SpellsLearned::Event::spell and
SpellsLearned::SendEvent(SpellItem*) are removed.

### Features

* add AddCellGrassTask and related ([51233b7](https://github.com/alandtse/CommonLibSSE-NG/commit/51233b7390fe3800dac05586bf522f0e51843687))
* add BSProceduralLightningController and related ([86dbefb](https://github.com/alandtse/CommonLibSSE-NG/commit/86dbefb1f43445045f1b2a1b9e4f0fbde90faed3))
* add BSProceduralLightningTasklet and related ([dfae4a4](https://github.com/alandtse/CommonLibSSE-NG/commit/dfae4a4ded534cde5a986acb7e9c025e5ba1a53c))
* add CombatBehavior classes ([8fd1ee2](https://github.com/alandtse/CommonLibSSE-NG/commit/8fd1ee25f4e93380471848df8dca15d4429fbfc1))
* add CombatBehaviorTreeNode::Ctor ([d121ecf](https://github.com/alandtse/CommonLibSSE-NG/commit/d121ecf419077ba267cf76c096155b4a1c794832))
* add more combat RE ([0e08b9a](https://github.com/alandtse/CommonLibSSE-NG/commit/0e08b9aef21e334e6b02a6e4d522576e2ebe14c7))
* add more CombatBehaviorTree stuff ([92cf0c6](https://github.com/alandtse/CommonLibSSE-NG/commit/92cf0c6ee0309a28bd5ae19fcdde29fa76f46549))
* **gfx:** add GFxCharEvent layout ([#362](https://github.com/alandtse/CommonLibSSE-NG/issues/362)) ([06ec1c5](https://github.com/alandtse/CommonLibSSE-NG/commit/06ec1c54b8bfe99249c5784f400b63b251c9ffa9))
* more grass RE ([4d48a4f](https://github.com/alandtse/CommonLibSSE-NG/commit/4d48a4f66b378e6af4f5fcdbc9849e3e847351db))
* projectile stuff ([4964b49](https://github.com/alandtse/CommonLibSSE-NG/commit/4964b49e5ed25ba9a3972ec9957187703c72ad2c))
* RE BGSAcousticSpaceListener and related ([c30e6e6](https://github.com/alandtse/CommonLibSSE-NG/commit/c30e6e639007e43bba4cd05636fcc084bb68eaac))
* **water:** add WaterFlag bits read by shader ([#440](https://github.com/alandtse/CommonLibSSE-NG/issues/440)) ([d3e6b5d](https://github.com/alandtse/CommonLibSSE-NG/commit/d3e6b5d7a33081aae8cbd64d569cd3ce0bd1510e))

### Bug Fixes

* **AE:** add missing id for ObjectTypeInfo::ReleaseData ([#359](https://github.com/alandtse/CommonLibSSE-NG/issues/359)) ([34b21de](https://github.com/alandtse/CommonLibSSE-NG/commit/34b21de5b497098bdf7d41071fdd20abe4d027a4))
* compilation ([84b2e60](https://github.com/alandtse/CommonLibSSE-NG/commit/84b2e601174c39055c226743d5a1c4349c38f970))
* correct GetWaterFogPassList return type ([#373](https://github.com/alandtse/CommonLibSSE-NG/issues/373)) ([a212a90](https://github.com/alandtse/CommonLibSSE-NG/commit/a212a9095e9052b875e554e6dde5bd131b532c75))
* fix template ([da1a899](https://github.com/alandtse/CommonLibSSE-NG/commit/da1a89925983eb3c1c79de7979683b091a1f8d37))
* merge ([32581d3](https://github.com/alandtse/CommonLibSSE-NG/commit/32581d3a9ada9892dd7339d4cc7fcf4abb869042))
* move and rename Actor::IsLeveled ([dfb5aea](https://github.com/alandtse/CommonLibSSE-NG/commit/dfb5aeac200102c8939d6957c790983befa72333))
* NiTimeController::Update vfunc ([8eff25e](https://github.com/alandtse/CommonLibSSE-NG/commit/8eff25e12bb3a2496acfa1ba1586eaf9d51a5b71))
* **papyrus:** invoke latent return type mapper ([#364](https://github.com/alandtse/CommonLibSSE-NG/issues/364)) ([43e19bb](https://github.com/alandtse/CommonLibSSE-NG/commit/43e19bb4f7ed1ebbc9f4c9d656bf89c4c0dcaeba))
* **re:** correct BSTSmallSharedArray::empty() ([#361](https://github.com/alandtse/CommonLibSSE-NG/issues/361)) ([3c80256](https://github.com/alandtse/CommonLibSSE-NG/commit/3c802562ef39368cb4c9668796cf3bf6b675d94f))
* restore LoadVertices arg, bound description ([9c391fc](https://github.com/alandtse/CommonLibSSE-NG/commit/9c391fcd920bed2929c24e64d1527e8af416e70a))
* **spellslearned:** drop bogus Event::spell ([#438](https://github.com/alandtse/CommonLibSSE-NG/issues/438)) ([1893652](https://github.com/alandtse/CommonLibSSE-NG/commit/1893652aa2cc788741707171f782a5de03a01071))
* template again ([84a6c39](https://github.com/alandtse/CommonLibSSE-NG/commit/84a6c39bbe1667ec0a2c43ed93736b233e33b5ae))
* typo ([505f514](https://github.com/alandtse/CommonLibSSE-NG/commit/505f514053e5f03b1c435ea5412f4d6671e1b2d3))
* virtual ArmorRatingVisitorBase dtor ([923eb94](https://github.com/alandtse/CommonLibSSE-NG/commit/923eb94bbec8ea269b3b89c883bfd7df14c47778))

## [12.2.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v12.1.0...v12.2.0) (2026-10-17)

### Features

* **bhkcollisionfilter:** add layer setters ([#434](https://github.com/alandtse/CommonLibSSE-NG/issues/434)) ([c041572](https://github.com/alandtse/CommonLibSSE-NG/commit/c0415723053e121eba320a789b657adcf2a90abf))
* **BSShaderAccumulator:** add RENDER_FLAG enum ([#436](https://github.com/alandtse/CommonLibSSE-NG/issues/436)) ([c3aa47a](https://github.com/alandtse/CommonLibSSE-NG/commit/c3aa47adb4ca1afbfb6e067ce45ef95580489a3e))
* **TESObjectCELL:** name all CellState values ([#435](https://github.com/alandtse/CommonLibSSE-NG/issues/435)) ([20efc0d](https://github.com/alandtse/CommonLibSSE-NG/commit/20efc0de728e6badb7ee327ded1256d4a0d8c612))

## [12.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v12.0.0...v12.1.0) (2026-10-11)

### Features

* **cmake:** publish a clang-cl prebuilt bundle ([#431](https://github.com/alandtse/CommonLibSSE-NG/issues/431)) ([58a0e61](https://github.com/alandtse/CommonLibSSE-NG/commit/58a0e611bf41653efad5aa3598327d10af4407f7))

## [12.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v11.0.0...v12.0.0) (2026-10-11)

### ⚠ BREAKING CHANGES

* **gfx:** name GFxMovieRoot focus/mouse fields (#423)
* **gfx:** realign GFxASCharacter virtuals (#422)

### Features

* **bslodtrishape:** add LOD trishape classes ([#430](https://github.com/alandtse/CommonLibSSE-NG/issues/430)) ([b165458](https://github.com/alandtse/CommonLibSSE-NG/commit/b1654584a779bb64260cd8f7331f01bfd95e2762))
* **gfx:** name GFxMovieRoot focus/mouse fields ([#423](https://github.com/alandtse/CommonLibSSE-NG/issues/423)) ([45906d7](https://github.com/alandtse/CommonLibSSE-NG/commit/45906d787a6793d047f05ef03c198ffed847e94e))
* **niskinpartition:** name draw and bone setter ([#427](https://github.com/alandtse/CommonLibSSE-NG/issues/427)) ([f1cb1c9](https://github.com/alandtse/CommonLibSSE-NG/commit/f1cb1c95dcf35b14f42ff66aba0bfb548a8a5dc1))

### Bug Fixes

* **extradata:** define ExtraDataList ctor and dtor ([#424](https://github.com/alandtse/CommonLibSSE-NG/issues/424)) ([c053727](https://github.com/alandtse/CommonLibSSE-NG/commit/c0537271d661eb78800f36a1e768ff519728fb3b))
* **gfx:** correct GFxMovieRoot safeRect offset ([#425](https://github.com/alandtse/CommonLibSSE-NG/issues/425)) ([c0c965c](https://github.com/alandtse/CommonLibSSE-NG/commit/c0c965ce036c2da06a1900f10f72edef5e6e3637))
* **gfx:** realign GFxASCharacter virtuals ([#422](https://github.com/alandtse/CommonLibSSE-NG/issues/422)) ([b0ff9ce](https://github.com/alandtse/CommonLibSSE-NG/commit/b0ff9ce38ba4a63de7058466f0539cac7a3d714d))

## [11.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v10.1.0...v11.0.0) (2026-10-04)

### ⚠ BREAKING CHANGES

* **magic:** MagicTarget::GetActiveEffectList is removed in VR-only builds
(use VisitActiveEffects or GetVRActiveEffectList) and returns nullptr on VR in
all-runtime builds; derived classes in builds that include VR override
GetActiveEffectListNative. NonActorMagicTarget and MiddleHighProcessData
activeEffects change type, and GetNthEffect now returns the nth effect.

Co-authored-by: Claude Sonnet 5.5 <noreply@anthropic.com>
* **VR:** hkbProjectStringData::rootPath is removed; the VR-only
PlayerControls notifyingHandlers, blockPlayerInput, unk1DA and unk1DC are
replaced by the VR handler pointers. VR sizes and offsets of the derived input
handlers change.

Co-authored-by: Claude Sonnet 5.5 <noreply@anthropic.com>
* MapCameraStates::Transition::zoomOrigin is removed,
MapMenu::AsIMapCameraCallbacks returns nullptr on VR, and the VR LocalMapMenu
renderer data drops renderTarget and renderMode. VR sizes change for BSThread
and subclasses, NiGeometryData, FaderData, ImageSpaceShaderParam and MapMenu.

Co-authored-by: Claude Sonnet 5.5 <noreply@anthropic.com>
* BSOcclusionBox::faces is replaced by corners and
BSOcclusionPlane::frustum by frustumPlanes, VR BSCullingProcess gains
ClearCollectedGeometry at slot 0x1A so TestBaseVisibility1-3 move up one slot
there, and the NiAVObject VR layout is corrected.

Co-authored-by: Claude Sonnet 5.5 <noreply@anthropic.com>
* **frustum:** BSCompoundFrustum::functionOperators is now BSTArray<Operator>
instead of BSTArray<void*>; code indexing it as an array of pointers no longer
compiles.

Co-authored-by: Claude Sonnet 5.5 <noreply@anthropic.com>

### Features

* **frustum:** add BSCompoundFrustum operators ([#412](https://github.com/alandtse/CommonLibSSE-NG/issues/412)) ([c8f5c3b](https://github.com/alandtse/CommonLibSSE-NG/commit/c8f5c3bcb39a1ac060611c5a0cc2fab5b749a8f3))
* **menutopic:** name seven unknown members ([#409](https://github.com/alandtse/CommonLibSSE-NG/issues/409)) ([e4b418b](https://github.com/alandtse/CommonLibSSE-NG/commit/e4b418bb681e52521d15bed94ab168585631dba0))
* **quest:** add UpdateCurrentInstanceGlobal ([#408](https://github.com/alandtse/CommonLibSSE-NG/issues/408)) ([95fd8d1](https://github.com/alandtse/CommonLibSSE-NG/commit/95fd8d1bf5f6c8da6f003862f06184513179011b))
* **VR:** add VR handlers, correct type layouts ([#416](https://github.com/alandtse/CommonLibSSE-NG/issues/416)) ([b5dd12d](https://github.com/alandtse/CommonLibSSE-NG/commit/b5dd12dee701d3382560f9aaa91b85785ac30696))

### Bug Fixes

* correct container layouts and struct sizes ([#419](https://github.com/alandtse/CommonLibSSE-NG/issues/419)) ([59a636e](https://github.com/alandtse/CommonLibSSE-NG/commit/59a636e2b9a62799340364f49974b6d2aeabe4cb))
* correct occlusion, culling, portal layouts ([#420](https://github.com/alandtse/CommonLibSSE-NG/issues/420)) ([da406d7](https://github.com/alandtse/CommonLibSSE-NG/commit/da406d78849938c11da90f2ab1449f44439a82e1))
* **decal:** name DECAL_CREATION_DATA fields ([#421](https://github.com/alandtse/CommonLibSSE-NG/issues/421)) ([f47074f](https://github.com/alandtse/CommonLibSSE-NG/commit/f47074fd1bfce89c707d2424ae9db20ac5ca7070))
* **magic:** use real MagicTarget VR virtuals ([#417](https://github.com/alandtse/CommonLibSSE-NG/issues/417)) ([62a1936](https://github.com/alandtse/CommonLibSSE-NG/commit/62a19369356e73654d8c38d3a8f02fc6c345a17d))

## [10.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v10.0.1...v10.1.0) (2026-09-30)

### Features

* `BSScript::Object::~Object` impl ([1730166](https://github.com/alandtse/CommonLibSSE-NG/commit/1730166ecab6e6d3d4b5411b62929d1cfd312e51))

### Bug Fixes

* **actor:** declare VR-only ModifyRotationZ ([#397](https://github.com/alandtse/CommonLibSSE-NG/issues/397)) ([9c6fe61](https://github.com/alandtse/CommonLibSSE-NG/commit/9c6fe616d06744a1c76e4371b07f2a7686616372))
* **actor:** swap charge refresh ids ([#404](https://github.com/alandtse/CommonLibSSE-NG/issues/404)) ([008515e](https://github.com/alandtse/CommonLibSSE-NG/commit/008515e8e44cebd85a9050f37918f4ca7fb9670c))
* **AE:** add 1.7 ids for two bindings ([#401](https://github.com/alandtse/CommonLibSSE-NG/issues/401)) ([6d61bd5](https://github.com/alandtse/CommonLibSSE-NG/commit/6d61bd546e9fdb16bb66b133b40b1ac9a68da462))
* **combatbehavior:** correct AE ids ([#390](https://github.com/alandtse/CommonLibSSE-NG/issues/390)) ([fc0ccee](https://github.com/alandtse/CommonLibSSE-NG/commit/fc0ccee34f5435993faaee185285e51c3a47ddee))
* **combatbehavior:** handle AE-inlined functions ([#393](https://github.com/alandtse/CommonLibSSE-NG/issues/393)) ([fb8203e](https://github.com/alandtse/CommonLibSSE-NG/commit/fb8203e0d8a38c7e73ca71129e54c1437af7a2fd))
* **combatbehaviortree:** bind the real constructor ([#389](https://github.com/alandtse/CommonLibSSE-NG/issues/389)) ([e8d43fb](https://github.com/alandtse/CommonLibSSE-NG/commit/e8d43fb3ab7388a8f4238cadb39cbd4ac2b24ff8))
* **inventory3d:** pass VR device to ToggleItemZoom ([#406](https://github.com/alandtse/CommonLibSSE-NG/issues/406)) ([bec5863](https://github.com/alandtse/CommonLibSSE-NG/commit/bec5863255c14231f55fe5918c11e4c57ba7131f))
* **inventorychanges:** correct GetItemCount AE ID ([#387](https://github.com/alandtse/CommonLibSSE-NG/issues/387)) ([e56fab0](https://github.com/alandtse/CommonLibSSE-NG/commit/e56fab069ebf93e774a6965d44402f6b6e95ce3e))
* **inventorychanges:** correct SetUniqueID AE ID ([#385](https://github.com/alandtse/CommonLibSSE-NG/issues/385)) ([724bf92](https://github.com/alandtse/CommonLibSSE-NG/commit/724bf92643d91587099bc9d4b3a2f1996605c13c))
* **inventoryentrydata:** swap SetWorn SE/AE IDs ([#388](https://github.com/alandtse/CommonLibSSE-NG/issues/388)) ([ebfaf78](https://github.com/alandtse/CommonLibSSE-NG/commit/ebfaf786e765cf33b473c3b938e196a1430ad4fd))
* **magiccaster:** correct PlayReleaseSound AE ID ([#394](https://github.com/alandtse/CommonLibSSE-NG/issues/394)) ([3a1fdf1](https://github.com/alandtse/CommonLibSSE-NG/commit/3a1fdf117f9f06f39a61649355c905be8c705643))
* **magic:** correct ForEachActiveEffect ID ([#407](https://github.com/alandtse/CommonLibSSE-NG/issues/407)) ([ad0b9fc](https://github.com/alandtse/CommonLibSSE-NG/commit/ad0b9fc14cf617c25f5df73ffe8ee4f3698402fa))
* **nitrishape:** move Unk_3B to NiTriShape ([#399](https://github.com/alandtse/CommonLibSSE-NG/issues/399)) ([3e61bdd](https://github.com/alandtse/CommonLibSSE-NG/commit/3e61bdd73a3867a058eefc7da69c25a19205ea87))
* pass missing arguments to six engine calls ([#402](https://github.com/alandtse/CommonLibSSE-NG/issues/402)) ([3100030](https://github.com/alandtse/CommonLibSSE-NG/commit/31000306ea96d1bf1fdcd14f5f45deb176a31cbb))
* pass the extra arguments AE 1.7 and VR read ([#403](https://github.com/alandtse/CommonLibSSE-NG/issues/403)) ([7b38593](https://github.com/alandtse/CommonLibSSE-NG/commit/7b38593c08cdcaf60371bb7414ec4f2bd5c7d5f6))
* **player:** pass the skill advance context ([#405](https://github.com/alandtse/CommonLibSSE-NG/issues/405)) ([82f1550](https://github.com/alandtse/CommonLibSSE-NG/commit/82f155034be31aec56d7c8010d6121cfe173bb46))
* **scaleform:** use AE 1.6 id for IsValidName ([1736f41](https://github.com/alandtse/CommonLibSSE-NG/commit/1736f41d8c5f24c300014c6ac85ca3c75a9c3946))
* stop two Dtor() calls freeing their object ([#395](https://github.com/alandtse/CommonLibSSE-NG/issues/395)) ([f298e23](https://github.com/alandtse/CommonLibSSE-NG/commit/f298e231d4958f27cacbbc1bd11dcc553b096a2b))
* sync change with commonlibsse-ng ([2415cc9](https://github.com/alandtse/CommonLibSSE-NG/commit/2415cc998b611d3f0ac15fcfeadca9c83b1bf7f8))
* **vr:** correct three virtual slots ([#396](https://github.com/alandtse/CommonLibSSE-NG/issues/396)) ([1fc6c44](https://github.com/alandtse/CommonLibSSE-NG/commit/1fc6c44a0c8a680a14905566d753d0ffcfb32124))
* **vr:** route shifted virtuals through wrappers ([#398](https://github.com/alandtse/CommonLibSSE-NG/issues/398)) ([de4950e](https://github.com/alandtse/CommonLibSSE-NG/commit/de4950e6807f59b4dc1f782cc44ef90d364d4bd7))

## [10.0.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v10.0.0...v10.0.1) (2026-09-30)

## [10.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v9.3.0...v10.0.0) (2026-09-28)

### ⚠ BREAKING CHANGES

* **package:** CreatePackage and SetPackType take PACKAGE_TYPE. Callers
passing PACKAGE_PROCEDURE_TYPE no longer compile; each such call passed a
value the engine reads as a different package type.

Co-authored-by: Claude Opus 5.5 (1M context) <noreply@anthropic.com>

### Bug Fixes

* **magic:** return the actor from GetTargetActor ([#382](https://github.com/alandtse/CommonLibSSE-NG/issues/382)) ([8702dcf](https://github.com/alandtse/CommonLibSSE-NG/commit/8702dcfd4d7445c0b3ceddee1668eb3edac3f58a))
* **package:** CreatePackage takes PACKAGE_TYPE ([#383](https://github.com/alandtse/CommonLibSSE-NG/issues/383)) ([2184d3f](https://github.com/alandtse/CommonLibSSE-NG/commit/2184d3f3d9abf6ccde5b41e75ddbd415d0b9cc28))

## [9.3.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v9.2.0...v9.3.0) (2026-09-28)

### Features

* fix NiSkinInstance::Create, add Dismember ([#384](https://github.com/alandtse/CommonLibSSE-NG/issues/384)) ([c23f062](https://github.com/alandtse/CommonLibSSE-NG/commit/c23f062b2c02e86b381408f80ecc89caa473fc66))

## [9.2.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v9.1.0...v9.2.0) (2026-09-27)

### Features

* **state:** add BuildCameraStateData ([#379](https://github.com/alandtse/CommonLibSSE-NG/issues/379)) ([ee6ebeb](https://github.com/alandtse/CommonLibSSE-NG/commit/ee6ebeb02a4575670015e19fe51992b7146145c7))

## [9.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v9.0.2...v9.1.0) (2026-09-24)

### Features

* **actor:** add ChangeHeadPart wrapper ([#375](https://github.com/alandtse/CommonLibSSE-NG/issues/375)) ([3ed84ea](https://github.com/alandtse/CommonLibSSE-NG/commit/3ed84ea498d915071659b1c0d6fdf7bab9da6345))

## [9.0.2](https://github.com/alandtse/CommonLibSSE-NG/compare/v9.0.1...v9.0.2) (2026-09-24)

### Bug Fixes

* **shadowstate:** fix constant offset type ([#378](https://github.com/alandtse/CommonLibSSE-NG/issues/378)) ([244562f](https://github.com/alandtse/CommonLibSSE-NG/commit/244562f77935996a184614896c16bc1f8cfcbdb5))

## [9.0.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v9.0.0...v9.0.1) (2026-09-23)

### Bug Fixes

* **actor:** correct GetCurrentAmmo dispatch ([#377](https://github.com/alandtse/CommonLibSSE-NG/issues/377)) ([33e6a96](https://github.com/alandtse/CommonLibSSE-NG/commit/33e6a966001d8c86e52be6e2b38262e6c346353e))

## [9.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v8.4.1...v9.0.0) (2026-09-21)

### ⚠ BREAKING CHANGES

* **HitData:** RE::HitData members at 0x74-0x7C are renamed to match
what the engine stores there; the layout and sizeof are unchanged.
Migrate as follows:

criticalDamageMult (0x7C) is removed and was actually reflectedDamage
(0x7C). It holds reflected melee damage, not a crit multiplier.
reflectedDamage (0x78) is now pushBack (0x78), a knockback force.
pushBack (0x74) is now unk74.
For crits, test HitData::Flag::kCritical. The crit bonus is a flat
value already included in totalDamage and physicalDamage.

### Bug Fixes

* correct GetWaterFogPassList return type ([#373](https://github.com/alandtse/CommonLibSSE-NG/issues/373)) ([3e6ac85](https://github.com/alandtse/CommonLibSSE-NG/commit/3e6ac85263ac0fba608705ecd40765616a5dff79))
* **HitData:** correct members at 0x74-0x7C ([#374](https://github.com/alandtse/CommonLibSSE-NG/issues/374)) ([a530b29](https://github.com/alandtse/CommonLibSSE-NG/commit/a530b2975417e25c06b1972757fc2a3ee48e2865))

## [8.4.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v8.4.0...v8.4.1) (2026-09-20)

### Bug Fixes

* **batchrenderer:** make SetupAndDrawPass static ([#372](https://github.com/alandtse/CommonLibSSE-NG/issues/372)) ([024eb91](https://github.com/alandtse/CommonLibSSE-NG/commit/024eb91a231043bc6187ae8597b28f8ddeb467b0))

## [8.4.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v8.3.0...v8.4.0) (2026-09-20)

### Features

* **batchrenderer:** add ClearAllRenderPasses ([#371](https://github.com/alandtse/CommonLibSSE-NG/issues/371)) ([0c02d8b](https://github.com/alandtse/CommonLibSSE-NG/commit/0c02d8bf4f404605182032b0fd4ee1678e87e94e))

## [8.3.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v8.2.0...v8.3.0) (2026-09-19)

### Features

* `RE::BSScript::Object::~Object` impl ([#366](https://github.com/alandtse/CommonLibSSE-NG/issues/366)) ([53f4a56](https://github.com/alandtse/CommonLibSSE-NG/commit/53f4a561a953fef2cd792d271a631e6ac66a2d43))
* **CombatProjectileAimController:** name fields ([#370](https://github.com/alandtse/CommonLibSSE-NG/issues/370)) ([f643c41](https://github.com/alandtse/CommonLibSSE-NG/commit/f643c41b85272e672773bbb4c40c5964d6e8ac9b))

### Bug Fixes

* **niskindata:** keep GetBoneData private ([#369](https://github.com/alandtse/CommonLibSSE-NG/issues/369)) ([e1702ad](https://github.com/alandtse/CommonLibSSE-NG/commit/e1702adb508eca8babcb87b183157da7a6b8b0c7))

## [8.2.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v8.1.0...v8.2.0) (2026-09-18)

### Features

* **actor:** add CombatProjectileAimController ([#368](https://github.com/alandtse/CommonLibSSE-NG/issues/368)) ([8bed776](https://github.com/alandtse/CommonLibSSE-NG/commit/8bed7767fd1b764e674ead359c05fe7e03d710d2))

### Bug Fixes

* **papyrus:** invoke latent return type mapper ([#364](https://github.com/alandtse/CommonLibSSE-NG/issues/364)) ([9b19e69](https://github.com/alandtse/CommonLibSSE-NG/commit/9b19e695a4a7277f7e0059261be8655ce7781219))
* **vr:** expose inventory-preview array layout ([#367](https://github.com/alandtse/CommonLibSSE-NG/issues/367)) ([4adaaae](https://github.com/alandtse/CommonLibSSE-NG/commit/4adaaaebdc2b026879b2903c68b15fbcfa5ca4ad))
* **vr:** expose RaceSexMenu runtime data ([#363](https://github.com/alandtse/CommonLibSSE-NG/issues/363)) ([a6af562](https://github.com/alandtse/CommonLibSSE-NG/commit/a6af562bba4f0b8255ab2237013e85ff7f4ac3f5))

## [8.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v8.0.1...v8.1.0) (2026-09-16)

### Features

* **gfx:** add GFxCharEvent layout ([#362](https://github.com/alandtse/CommonLibSSE-NG/issues/362)) ([7ffe4f1](https://github.com/alandtse/CommonLibSSE-NG/commit/7ffe4f19ac3d2a294da95690bacfee99ec60e13d))

## [8.0.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v8.0.0...v8.0.1) (2026-09-13)

### Bug Fixes

* **AE:** add missing id for ObjectTypeInfo::ReleaseData ([#359](https://github.com/alandtse/CommonLibSSE-NG/issues/359)) ([bbd0d3f](https://github.com/alandtse/CommonLibSSE-NG/commit/bbd0d3f452575ba310757b141537e8ecc8cf4a78))
* **re:** correct BSTSmallSharedArray::empty() ([#361](https://github.com/alandtse/CommonLibSSE-NG/issues/361)) ([fd13f06](https://github.com/alandtse/CommonLibSSE-NG/commit/fd13f062878cfb4145dbb2be76485b482eff5831))
* **skse:** set V5 flag in plugin declarations ([#360](https://github.com/alandtse/CommonLibSSE-NG/issues/360)) ([98c8df0](https://github.com/alandtse/CommonLibSSE-NG/commit/98c8df05f1c05915b16af45181c7638ef925f465)), closes [#310](https://github.com/alandtse/CommonLibSSE-NG/issues/310)
* **xmake:** define multi-runtime targeting ([#357](https://github.com/alandtse/CommonLibSSE-NG/issues/357)) ([d8d560d](https://github.com/alandtse/CommonLibSSE-NG/commit/d8d560d44f0a0bbcb0a489c7679adb7c65744c49))
* **xmake:** enable patch-site diagnostics ([#358](https://github.com/alandtse/CommonLibSSE-NG/issues/358)) ([770dc12](https://github.com/alandtse/CommonLibSSE-NG/commit/770dc1210dff859ee2aec2840b7e58ff4c92e109)), closes [#232](https://github.com/alandtse/CommonLibSSE-NG/issues/232)

## [8.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v7.5.4...v8.0.0) (2026-09-12)

### ⚠ BREAKING CHANGES

* **re:** Consolidates duplicate BSShaderAccumulator declarations. To migrate:
- Replace `#include "RE/S/ShaderAccumulator.h"` with `#include "RE/B/BSShaderAccumulator.h"`.
- Rename `FinishAccumulatingPreResolveDepth` call sites to `FinishAccumulatingDispatch`.
- Access accumulator flags (`firstPerson`, `drawDecals`) via `GetRuntimeFlags()` instead of `GetRuntimeData()`.
- Use `GetFlatRuntimeData()` or `GetVRRuntimeData()` for runtime-specific fields prior to the shared render-state tail.
- Cast or use the scoped `RENDER_MODE` enum when comparing `renderMode`.

Co-authored-by: Claude Code <noreply@anthropic.com>

### Features

* **rex:** add a REX::W32 to SDK type bridge ([#352](https://github.com/alandtse/CommonLibSSE-NG/issues/352)) ([80bf621](https://github.com/alandtse/CommonLibSSE-NG/commit/80bf62138fc7ab94195bbe84610a3e0edeffbfc0))

### Bug Fixes

* **vr:** correct NiCamera runtime offset ([#353](https://github.com/alandtse/CommonLibSSE-NG/issues/353)) ([c919ccc](https://github.com/alandtse/CommonLibSSE-NG/commit/c919cccd978e3e7c45208ea329cce5004c681262))

### Code Refactoring

* **re:** consolidate BSShaderAccumulator ([#332](https://github.com/alandtse/CommonLibSSE-NG/issues/332)) ([38e6399](https://github.com/alandtse/CommonLibSSE-NG/commit/38e6399e56d6b3c297183a2b135818257949a474))

## [7.5.4](https://github.com/alandtse/CommonLibSSE-NG/compare/v7.5.3...v7.5.4) (2026-09-12)

### Bug Fixes

* **input:** correct cached button event layout ([#347](https://github.com/alandtse/CommonLibSSE-NG/issues/347)) ([2994ab4](https://github.com/alandtse/CommonLibSSE-NG/commit/2994ab4f614dcbc69eaedc091da5c6c6e7bcaa78))
* **input:** correct cached event array offsets ([#348](https://github.com/alandtse/CommonLibSSE-NG/issues/348)) ([0db97a2](https://github.com/alandtse/CommonLibSSE-NG/commit/0db97a2dbb8ed5eaa8e8ee4fd0b058dbc6bc613b))
* **NiSkinData:** make accessors public ([#349](https://github.com/alandtse/CommonLibSSE-NG/issues/349)) ([2515f86](https://github.com/alandtse/CommonLibSSE-NG/commit/2515f86d1c7afca159653681eb675eedcc39e024))

## [7.5.3](https://github.com/alandtse/CommonLibSSE-NG/compare/v7.5.2...v7.5.3) (2026-09-12)

### Bug Fixes

* **AE:** correct PlayerCharacter 1.7.x accessors ([#343](https://github.com/alandtse/CommonLibSSE-NG/issues/343)) ([15c399d](https://github.com/alandtse/CommonLibSSE-NG/commit/15c399d7fb22d70706303066f471618022cf4baa))

## [7.5.2](https://github.com/alandtse/CommonLibSSE-NG/compare/v7.5.1...v7.5.2) (2026-09-11)

## [7.5.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v7.5.0...v7.5.1) (2026-09-09)

### Bug Fixes

* **runtime:** fix BSMultiStreamInstanceTriShape vtable ([#341](https://github.com/alandtse/CommonLibSSE-NG/issues/341)) ([16e4761](https://github.com/alandtse/CommonLibSSE-NG/commit/16e4761aed090ffbd3a39da7fb9679be6476028d))

## [7.5.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v7.4.0...v7.5.0) (2026-09-09)

### Features

* `LocksPicked` ([4f21540](https://github.com/alandtse/CommonLibSSE-NG/commit/4f2154008b77894d66d8c890a5e3e8ae0057dce3))
* `TESObjectREFR::AddLockChange` ([7fa99e8](https://github.com/alandtse/CommonLibSSE-NG/commit/7fa99e800930fc6a602f770e752a4467261fd294))
* add Actor::GetControllingActor ([ce850df](https://github.com/alandtse/CommonLibSSE-NG/commit/ce850df09307e23ec768fc54cf78558b373565c5))
* add audio reset lifecycle helpers ([a4df64c](https://github.com/alandtse/CommonLibSSE-NG/commit/a4df64c56e8bb335cb4a60b75b8454afb68f8eef))
* add BGSAutoWater 💀 ([e34b20a](https://github.com/alandtse/CommonLibSSE-NG/commit/e34b20a989bc7dfa33ef2b96d7978277aab149b3))
* add BGSAutoWater funcs ([a098919](https://github.com/alandtse/CommonLibSSE-NG/commit/a098919baf6078af398c351298885d7e94cff51f))
* add cubemap rendering RE ([72db577](https://github.com/alandtse/CommonLibSSE-NG/commit/72db5778b1f555d33dd8f08e56e4db72c91cc66f))
* add SE IDs ([0687032](https://github.com/alandtse/CommonLibSSE-NG/commit/0687032b3d821c89cf0d4b0c7f7bc906ffa4f7e6))
* add support for SKSE64 preloading ([e51effc](https://github.com/alandtse/CommonLibSSE-NG/commit/e51effcdc7f28113284808276ec4fcf49e858e44))
* AttackBlockHandler BSFixedStrings ([5466340](https://github.com/alandtse/CommonLibSSE-NG/commit/5466340bf1dbee7476f5b1e6bd473ce0dc1967e1))
* complete renderer target RE ([6e32b28](https://github.com/alandtse/CommonLibSSE-NG/commit/6e32b288faafe35d7dde3d4b4af09175a0a16427))
* even more terrain RE ([b2d0030](https://github.com/alandtse/CommonLibSSE-NG/commit/b2d0030fcccb2482f7a89236285130dea8cee8eb))
* expose inventory materialization helpers ([ecefba2](https://github.com/alandtse/CommonLibSSE-NG/commit/ecefba215dd65227e4c6c564c7fc8cdf6f70f856))
* expose inventory refresh helpers ([9b1842b](https://github.com/alandtse/CommonLibSSE-NG/commit/9b1842bf2592820398caeba5efd4e24a7b7710a7))
* expose renderer lighting RE ([2a282f3](https://github.com/alandtse/CommonLibSSE-NG/commit/2a282f358e552661782cbcf47675e59840a8ce68))
* havok RE ([2db5b02](https://github.com/alandtse/CommonLibSSE-NG/commit/2db5b02657cc636aa8f7e9ae5c0790e76efa725e))
* misc RE ([4229a36](https://github.com/alandtse/CommonLibSSE-NG/commit/4229a36ea348a8b5ccc9411fc55be714b485f076))
* misc RE ([7b3a736](https://github.com/alandtse/CommonLibSSE-NG/commit/7b3a73642c8080b6911b8cd2f4436c68cc877650))
* misc RE ([adad57b](https://github.com/alandtse/CommonLibSSE-NG/commit/adad57b5d445768f8b0c95dd8bca1ccba1b00a5b))
* more havok ([899b593](https://github.com/alandtse/CommonLibSSE-NG/commit/899b593206bd1e0023a6f05a3d168adf832db88a))
* more terrain RE ([6bf4ed3](https://github.com/alandtse/CommonLibSSE-NG/commit/6bf4ed38e18a1b7435db30f44cbd3c020079c59f))
* more terrain RE ([67094da](https://github.com/alandtse/CommonLibSSE-NG/commit/67094dad27d8d8918021121f7fba86902afe34ec))
* more TerrainDB RE ([0e2bc8d](https://github.com/alandtse/CommonLibSSE-NG/commit/0e2bc8d73d0d9437aea1e239ccabf2e66e4b8186))
* name inventory update state ([830bf85](https://github.com/alandtse/CommonLibSSE-NG/commit/830bf85bbed61bcbf06628869d8057b64a5a4c16))
* RE Cursed Terrain stuff ([680a927](https://github.com/alandtse/CommonLibSSE-NG/commit/680a9271e797ee43661ca89de3c2ebc7b6a1a381))
* render world functions RE ([de8d426](https://github.com/alandtse/CommonLibSSE-NG/commit/de8d4261588934ed50b907a6b3ee7b098c602d6e))

### Bug Fixes

* 1.5 guards in `API.h`, `Interfaces.cpp/h` ([89122a9](https://github.com/alandtse/CommonLibSSE-NG/commit/89122a97e82353a05b7360e75e3db94b6b663d73))
* bscubemapcamera ([11608df](https://github.com/alandtse/CommonLibSSE-NG/commit/11608df4779238bde905ec62adca2498f282438f))
* BSInputEventQueue ([6787250](https://github.com/alandtse/CommonLibSSE-NG/commit/67872501455efc70fc17967332015561bd184a3a))
* compilation ([53e6783](https://github.com/alandtse/CommonLibSSE-NG/commit/53e67835c25143c256f9aea325af7945b7ebfb88))
* correct SE cubemap renderer relocations ([8abfc5b](https://github.com/alandtse/CommonLibSSE-NG/commit/8abfc5b5a6386bf1325087c6849cbcc494a831dc))
* disable defualt log output for 1.5 ([0dbea7c](https://github.com/alandtse/CommonLibSSE-NG/commit/0dbea7cbb049daf969e2e43bcbaa549ec6bf68ef))
* FOCollisionListener dtor offset ([6db86b5](https://github.com/alandtse/CommonLibSSE-NG/commit/6db86b5c43916f3a812d015633b84ef00e4a1907))
* hkpContactMgr::type ([33c13a6](https://github.com/alandtse/CommonLibSSE-NG/commit/33c13a6d340b7f657cb0963319bed956970f2fac))
* includes in BSImagespaceShader, BSShader, and ImageSpaceEffect headers ([9c4cede](https://github.com/alandtse/CommonLibSSE-NG/commit/9c4cedef1ae2cfbfdb74bf554746a54fff67a83e))
* InputDevices and related ([f6d0882](https://github.com/alandtse/CommonLibSSE-NG/commit/f6d0882451a48df733d3d48c8e1e92115dc3a117))
* MessageBoxMenu::Create ID ([c5f7edf](https://github.com/alandtse/CommonLibSSE-NG/commit/c5f7edf096f110ac4cb3f5977a482b7e6a82d36a))
* minor tweaks ([667d2b5](https://github.com/alandtse/CommonLibSSE-NG/commit/667d2b5efbbf8cea635c5a90c45b071e73cec668))
* more cleanup ([5f77de8](https://github.com/alandtse/CommonLibSSE-NG/commit/5f77de80924fcaa5cbc02efcfa82b5c33ee58891))
* revert disabling log by default for 1.5 ([fd6cf95](https://github.com/alandtse/CommonLibSSE-NG/commit/fd6cf95bc8cba312088659548588dc4fca49cac4))
* Sky->IsRaining and sky->IsSnowing ([3701442](https://github.com/alandtse/CommonLibSSE-NG/commit/37014424657a21d5ca8ae7ab41a7564a39cdf2ad))
* sort `API` funcs ([83658ea](https://github.com/alandtse/CommonLibSSE-NG/commit/83658ea53868bcc9c73259516e791b319faac26f))
* **sync:** correct RE discrepancies, build gaps, and CI overlay-ports ([f3662ac](https://github.com/alandtse/CommonLibSSE-NG/commit/f3662acd7bbe9bfda5b0841859c5d29696413236))
* **sync:** restore SKSE::log::init() lost in the merge ([df27da7](https://github.com/alandtse/CommonLibSSE-NG/commit/df27da78daa780259f92d3c61ecf6c927bb18225))
* **sync:** runtime-dispatch SE/AE layout divergence, drop TODOs ([72c7031](https://github.com/alandtse/CommonLibSSE-NG/commit/72c7031a15f159fc230bceeea38f1eb5bb9673b3))
* TES class ([313cda9](https://github.com/alandtse/CommonLibSSE-NG/commit/313cda9bc14403aa20bd9be3692de26d2111a547))
* wrong BSTScatterTableFixedParent order ([cba1063](https://github.com/alandtse/CommonLibSSE-NG/commit/cba1063ddd982a97620e8da4232831ed486a010c))

## [7.4.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v7.3.0...v7.4.0) (2026-09-07)

### Features

* **water:** add BGSWaterCollisionManager types ([#338](https://github.com/alandtse/CommonLibSSE-NG/issues/338)) ([f684855](https://github.com/alandtse/CommonLibSSE-NG/commit/f68485576df7faf8b41026a09e3fde925031243f))

## [7.3.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v7.2.0...v7.3.0) (2026-09-07)

### Features

* **decal:** add BGSDecalManager::ApplyDecal binding ([#335](https://github.com/alandtse/CommonLibSSE-NG/issues/335)) ([6b1eac1](https://github.com/alandtse/CommonLibSSE-NG/commit/6b1eac17721e8ae13656cce25a598753487bd8a0))

### Bug Fixes

* **variable:** pack null handles as typed None ([#337](https://github.com/alandtse/CommonLibSSE-NG/issues/337)) ([e44731e](https://github.com/alandtse/CommonLibSSE-NG/commit/e44731e04d255d7e2f0f66f369cf6f3ee6b23223))

## [7.2.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v7.1.0...v7.2.0) (2026-09-03)

### Features

* **actor:** add PlayerCharacter::StartWaiting/Actor::StartSleeping ([#331](https://github.com/alandtse/CommonLibSSE-NG/issues/331)) ([8492509](https://github.com/alandtse/CommonLibSSE-NG/commit/84925090fc813f70686c27fae650933453af574e))
* **menu:** add MenuEventHandlerEx adapter ([#329](https://github.com/alandtse/CommonLibSSE-NG/issues/329)) ([140b776](https://github.com/alandtse/CommonLibSSE-NG/commit/140b776e4fc11095d6f172f594e899076b9c9886))

### Bug Fixes

* **vr:** correct render-mode 24 enum name ([#330](https://github.com/alandtse/CommonLibSSE-NG/issues/330)) ([f905c52](https://github.com/alandtse/CommonLibSSE-NG/commit/f905c520a402b6891ab4c4f00184024681571664))

## [7.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v7.0.0...v7.1.0) (2026-09-02)

### Features

* **havok:** expand havok RE coverage, fix 2 layout bugs ([#327](https://github.com/alandtse/CommonLibSSE-NG/issues/327)) ([231543d](https://github.com/alandtse/CommonLibSSE-NG/commit/231543d61bc511865f1954f3eb2768732452c1d6))

### Bug Fixes

* **inventory:** default IItemChangeVisitor dtors ([#328](https://github.com/alandtse/CommonLibSSE-NG/issues/328)) ([8339e6d](https://github.com/alandtse/CommonLibSSE-NG/commit/8339e6d37f66448144d8ee25afb6a0e1a5486bea))
* **vr:** correct PlayerCharacter VR/perk-entry-point layout ([#326](https://github.com/alandtse/CommonLibSSE-NG/issues/326)) ([b105ce1](https://github.com/alandtse/CommonLibSSE-NG/commit/b105ce17a26152a36d501a2debb50ea44aac9fac))

## [7.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.8.0...v7.0.0) (2026-08-30)

### ⚠ BREAKING CHANGES

* **state:** direct state->frameCount / ->insideFrame / ->useEarlyZ access no longer compiles on ENABLE_SKYRIM_AE builds; use State::GetFrameCount() / GetInsideFrame() / GetUseEarlyZ() instead.

Co-authored-by: Claude Sonnet 5 <noreply@anthropic.com>

### Bug Fixes

* **state:** version AE>=1.7.99 frame fields ([#325](https://github.com/alandtse/CommonLibSSE-NG/issues/325)) ([86adeb8](https://github.com/alandtse/CommonLibSSE-NG/commit/86adeb8fba59f88aa613185bf10c90442bb41241))

## [6.8.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.7.1...v6.8.0) (2026-08-30)

### Features

* **ni:** type NiBinaryExtraData/BSFaceGenBaseMorphExtraData ([#323](https://github.com/alandtse/CommonLibSSE-NG/issues/323)) ([ef8d249](https://github.com/alandtse/CommonLibSSE-NG/commit/ef8d249e805c82d4833ff7713ae1c2e7daf2ece3))
* **ni:** type NiTriShapeData/NiTriStripsData/NiTriStrips ([#322](https://github.com/alandtse/CommonLibSSE-NG/issues/322)) ([8fb03ef](https://github.com/alandtse/CommonLibSSE-NG/commit/8fb03eff4cfad6b2a7976df7760783e030555a57))
* **racesexmenu:** type headPart/slider fields ([#321](https://github.com/alandtse/CommonLibSSE-NG/issues/321)) ([8eccdad](https://github.com/alandtse/CommonLibSSE-NG/commit/8eccdad356726dc0f1d3449786c58d636242eb3f))

### Bug Fixes

* **menu:** correct AE id for BSTArray overload ([#317](https://github.com/alandtse/CommonLibSSE-NG/issues/317)) ([73a196a](https://github.com/alandtse/CommonLibSSE-NG/commit/73a196ab74a35bb67a12a9e27b4b715b01888b07))

## [6.7.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.7.0...v6.7.1) (2026-08-26)

### Bug Fixes

* **actor:** correct SetFireNode vtable slot ([#312](https://github.com/alandtse/CommonLibSSE-NG/issues/312)) ([902c58a](https://github.com/alandtse/CommonLibSSE-NG/commit/902c58a9fd3523e89e128539e2b1245e9fe5ef12)), closes [#311](https://github.com/alandtse/CommonLibSSE-NG/issues/311) [ersh1/Precision#4](https://github.com/ersh1/Precision/issues/4) [#311](https://github.com/alandtse/CommonLibSSE-NG/issues/311) [#311](https://github.com/alandtse/CommonLibSSE-NG/issues/311)

## [6.7.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.6.3...v6.7.0) (2026-08-24)

### Features

* flag for address library v5 compatibility ([#310](https://github.com/alandtse/CommonLibSSE-NG/issues/310)) ([d8b0acd](https://github.com/alandtse/CommonLibSSE-NG/commit/d8b0acd80b5dea2ef1e0549f78a36bd57ad5144d))

## [6.6.3](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.6.2...v6.6.3) (2026-08-23)

### Bug Fixes

* correct MapMenu/LocalMapMenu runtime-data layout ([#309](https://github.com/alandtse/CommonLibSSE-NG/issues/309)) ([7ae1c97](https://github.com/alandtse/CommonLibSSE-NG/commit/7ae1c9768c11cca293a1a4c9e6a0c55e8f4d55ae))

## [6.6.2](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.6.1...v6.6.2) (2026-08-23)

### Bug Fixes

* **state:** correct RUNTIME_DATA offset for 1.7.99 ([#307](https://github.com/alandtse/CommonLibSSE-NG/issues/307)) ([57cb667](https://github.com/alandtse/CommonLibSSE-NG/commit/57cb66769af52e3e3d2d073838d9303a07f0f743))
* **state:** rename unk055 to useEarlyZ ([#308](https://github.com/alandtse/CommonLibSSE-NG/issues/308)) ([cce62f1](https://github.com/alandtse/CommonLibSSE-NG/commit/cce62f1a0d82eeb9c9905fc865301b76c74bffbc))

## [6.6.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.6.0...v6.6.1) (2026-08-22)

### Bug Fixes

* **AE:** fix offset gaps in SkyrimVM/PlayerCharacter ([#306](https://github.com/alandtse/CommonLibSSE-NG/issues/306)) ([68ae73e](https://github.com/alandtse/CommonLibSSE-NG/commit/68ae73e1cb99cdf81cd406918531d0570fe1e332))

## [6.6.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.5.0...v6.6.0) (2026-08-22)

### Features

* **cmake:** add Linux-host cross-compile support via clang-cl+xwin ([#302](https://github.com/alandtse/CommonLibSSE-NG/issues/302)) ([848b3f9](https://github.com/alandtse/CommonLibSSE-NG/commit/848b3f9daace475aa49f539dee0c91c8e313b359)), closes [#300](https://github.com/alandtse/CommonLibSSE-NG/issues/300) [#215](https://github.com/alandtse/CommonLibSSE-NG/issues/215) [#215](https://github.com/alandtse/CommonLibSSE-NG/issues/215)

## [6.5.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.4.0...v6.5.0) (2026-08-22)

### Features

* **re:** model AE 1.7.99 layout changes ([#298](https://github.com/alandtse/CommonLibSSE-NG/issues/298)) ([9b1b041](https://github.com/alandtse/CommonLibSSE-NG/commit/9b1b041b9686525039e8ec587887ea29b749ab8f))

## [6.4.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.3.5...v6.4.0) (2026-08-21)

### Features

* **rel:** support AE 1.7.99 address library format 5 ([#299](https://github.com/alandtse/CommonLibSSE-NG/issues/299)) ([7b47c5a](https://github.com/alandtse/CommonLibSSE-NG/commit/7b47c5a8f1772ed2331aebdb7035fac48d3c19ca))

## [6.3.5](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.3.4...v6.3.5) (2026-08-21)

### Bug Fixes

* **rel:** find exe via GetModuleHandleW(nullptr) ([#295](https://github.com/alandtse/CommonLibSSE-NG/issues/295)) ([d38040b](https://github.com/alandtse/CommonLibSSE-NG/commit/d38040b8bf533b7611d7b59e752f3792a807a76f))

## [6.3.4](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.3.3...v6.3.4) (2026-08-18)

## [6.3.3](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.3.2...v6.3.3) (2026-08-18)

## [6.3.2](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.3.1...v6.3.2) (2026-08-16)

## [6.3.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.3.0...v6.3.1) (2026-08-15)

## [6.3.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.2.0...v6.3.0) (2026-08-14)

## [6.2.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.1.1...v6.2.0) (2026-08-12)

## [6.1.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.1.0...v6.1.1) (2026-08-07)

## [6.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v6.0.0...v6.1.0) (2026-08-05)

## [6.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v5.4.2...v6.0.0) (2026-07-31)

## [5.4.2](https://github.com/alandtse/CommonLibSSE-NG/compare/v5.4.1...v5.4.2) (2026-07-29)

## [5.4.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v5.4.0...v5.4.1) (2026-07-29)

## [5.4.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v5.3.0...v5.4.0) (2026-07-28)

## [5.3.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v5.2.0...v5.3.0) (2026-07-28)

## [5.2.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v5.1.1...v5.2.0) (2026-07-28)

## [5.1.1](https://github.com/alandtse/CommonLibSSE-NG/compare/v5.1.0...v5.1.1) (2026-07-27)

## [5.1.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v5.0.0...v5.1.0) (2026-07-26)

## [5.0.0](https://github.com/alandtse/CommonLibSSE-NG/compare/v4.39.3...v5.0.0) (2026-07-26)

## [4.39.3](https://github.com/alandtse/CommonLibVR/compare/v4.39.2...v4.39.3) (2026-07-24)

## [4.39.2](https://github.com/alandtse/CommonLibVR/compare/v4.39.1...v4.39.2) (2026-07-22)

## [4.39.1](https://github.com/alandtse/CommonLibVR/compare/v4.39.0...v4.39.1) (2026-07-21)

## [4.39.0](https://github.com/alandtse/CommonLibVR/compare/v4.38.0...v4.39.0) (2026-07-20)

## [4.38.0](https://github.com/alandtse/CommonLibVR/compare/v4.37.0...v4.38.0) (2026-07-17)

## [4.37.0](https://github.com/alandtse/CommonLibVR/compare/v4.36.5...v4.37.0) (2026-07-13)

## [4.36.5](https://github.com/alandtse/CommonLibVR/compare/v4.36.4...v4.36.5) (2026-07-12)

## [4.36.4](https://github.com/alandtse/CommonLibVR/compare/v4.36.3...v4.36.4) (2026-07-12)

## [4.36.3](https://github.com/alandtse/CommonLibVR/compare/v4.36.2...v4.36.3) (2026-07-11)

## [4.36.2](https://github.com/alandtse/CommonLibVR/compare/v4.36.1...v4.36.2) (2026-07-06)

## [4.36.1](https://github.com/alandtse/CommonLibVR/compare/v4.36.0...v4.36.1) (2026-07-06)

## [4.36.0](https://github.com/alandtse/CommonLibVR/compare/v4.35.2...v4.36.0) (2026-07-06)

## [4.35.2](https://github.com/alandtse/CommonLibVR/compare/v4.35.1...v4.35.2) (2026-07-03)

## [4.35.1](https://github.com/alandtse/CommonLibVR/compare/v4.35.0...v4.35.1) (2026-07-03)

## [4.35.0](https://github.com/alandtse/CommonLibVR/compare/v4.34.1...v4.35.0) (2026-07-02)

## [4.34.1](https://github.com/alandtse/CommonLibVR/compare/v4.34.0...v4.34.1) (2026-07-02)

## [4.34.0](https://github.com/alandtse/CommonLibVR/compare/v4.33.2...v4.34.0) (2026-07-02)

## [4.33.2](https://github.com/alandtse/CommonLibVR/compare/v4.33.1...v4.33.2) (2026-07-01)

## [4.33.1](https://github.com/alandtse/CommonLibVR/compare/v4.33.0...v4.33.1) (2026-06-29)

## [4.33.0](https://github.com/alandtse/CommonLibVR/compare/v4.32.0...v4.33.0) (2026-06-27)

## [4.32.0](https://github.com/alandtse/CommonLibVR/compare/v4.31.0...v4.32.0) (2026-06-27)

## [4.31.0](https://github.com/alandtse/CommonLibVR/compare/v4.30.0...v4.31.0) (2026-06-20)

### Features

* **vr:** type BSOpenVRControllerDevice controller state ([#190](https://github.com/alandtse/CommonLibVR/issues/190)) ([1864851](https://github.com/alandtse/CommonLibVR/commit/1864851eafd11d4f829fb8666640806c647a4253))

## [4.30.0](https://github.com/alandtse/CommonLibVR/compare/v4.29.0...v4.30.0) (2026-06-20)

### Features

* add BSIStream with DecompressLipData ([#188](https://github.com/alandtse/CommonLibVR/issues/188)) ([9609035](https://github.com/alandtse/CommonLibVR/commit/96090356bf15751e819e5adcf78f3f8b4ed06cec))

## [4.29.0](https://github.com/alandtse/CommonLibVR/compare/v4.28.0...v4.29.0) (2026-06-17)

### Features

* **playercharacter:** add UsePoisonFromInventory ([#186](https://github.com/alandtse/CommonLibVR/issues/186)) ([3a2b0e5](https://github.com/alandtse/CommonLibVR/commit/3a2b0e5f2d91183fc0d659852b5d8b5ba35ec83b))
* **re:** add ShadowSceneNode::ResetScene ([#185](https://github.com/alandtse/CommonLibVR/issues/185)) ([c4ce876](https://github.com/alandtse/CommonLibVR/commit/c4ce8760be5037ce931f2000451d448039138dc0))

## [4.28.0](https://github.com/alandtse/CommonLibVR/compare/v4.27.0...v4.28.0) (2026-06-14)

### Features

* type discovered struct fields from Ghidra ([#184](https://github.com/alandtse/CommonLibVR/issues/184)) ([9813abe](https://github.com/alandtse/CommonLibVR/commit/9813abefd0c003e761940f74a01e8055adf97e30))

### Bug Fixes

* resolve packed enum IDs per-runtime ([#179](https://github.com/alandtse/CommonLibVR/issues/179)) ([fa60781](https://github.com/alandtse/CommonLibVR/commit/fa60781748569344fab2f51de1dd43ff71a28b3e))

## [4.27.0](https://github.com/alandtse/CommonLibVR/compare/v4.26.2...v4.27.0) (2026-06-12)

### Features

* add actor func, misc cleanup ([5904b41](https://github.com/alandtse/CommonLibVR/commit/5904b4179c0dd28555b87e3a2bb689170fb249f8))
* add actor funcs ([03c49b5](https://github.com/alandtse/CommonLibVR/commit/03c49b5bfc031a137bc20d93fb6785ad0f8db1c0))
* add adjustments from Clib-NG ([1239701](https://github.com/alandtse/CommonLibVR/commit/1239701a505f3da5604d1f013b66c9018917a061))
* add BGSConstructFormsInAllFilesMap::count ([b19c377](https://github.com/alandtse/CommonLibVR/commit/b19c37732f13951e1dc753262ff9c1966d3ba29a))
* merge po3 ([cf748d1](https://github.com/alandtse/CommonLibVR/commit/cf748d16f06c9442623f2e7f4fd4ff72d9c00f82))
* merge po3 ([d5f523c](https://github.com/alandtse/CommonLibVR/commit/d5f523cdf975064319f6c6bbdc34aada1007f5a0))
* player controls RE ([f0d2071](https://github.com/alandtse/CommonLibVR/commit/f0d2071e584547f85d9b603ec6b3a6101426b11b))
* RE MessageBox ([de3fac0](https://github.com/alandtse/CommonLibVR/commit/de3fac052bf1570320849c605dd2b79eac1dc526))

## [4.26.2](https://github.com/alandtse/CommonLibVR/compare/v4.26.1...v4.26.2) (2026-06-06)

### Bug Fixes

* MenuEventHandler VR vtable shift ([#177](https://github.com/alandtse/CommonLibVR/issues/177)) ([6b48ca9](https://github.com/alandtse/CommonLibVR/commit/6b48ca992424b3fa9b1a8c61758244da531b6ed1))
* remove phantom ISGraphicsTextureFilterMode IS effect ([#178](https://github.com/alandtse/CommonLibVR/issues/178)) ([5126c68](https://github.com/alandtse/CommonLibVR/commit/5126c68e8610b1b24a6a4ca092912e4b0afebf17))

## [4.26.1](https://github.com/alandtse/CommonLibVR/compare/v4.26.0...v4.26.1) (2026-06-05)

### Bug Fixes

* **prebuilt:** support multi-config generators ([#175](https://github.com/alandtse/CommonLibVR/issues/175)) ([3b7207a](https://github.com/alandtse/CommonLibVR/commit/3b7207a02f250cecdebbcac8c31292ff00c6c0e7))

## [4.26.0](https://github.com/alandtse/CommonLibVR/compare/v4.25.2...v4.26.0) (2026-06-05)

### Features

* **prebuilt:** superset, multi-config, CRT guard ([#174](https://github.com/alandtse/CommonLibVR/issues/174)) ([66f257a](https://github.com/alandtse/CommonLibVR/commit/66f257a44ba4041871730803ef8df4d8fe905932)), closes [#173](https://github.com/alandtse/CommonLibVR/issues/173) [#173](https://github.com/alandtse/CommonLibVR/issues/173) [open-shaders#103](https://github.com/alandtse/open-shaders/issues/103) [EngineFixesSkyrim64#10](https://github.com/alandtse/EngineFixesSkyrim64/issues/10)

## [4.25.2](https://github.com/alandtse/CommonLibVR/compare/v4.25.1...v4.25.2) (2026-06-04)

### Bug Fixes

* allocate correct size in Create() ([#172](https://github.com/alandtse/CommonLibVR/issues/172)) ([e85f13b](https://github.com/alandtse/CommonLibVR/commit/e85f13b9a0655f5d24bc532c90dbd392a613a07a)), closes [#120](https://github.com/alandtse/CommonLibVR/issues/120)

## [4.25.1](https://github.com/alandtse/CommonLibVR/compare/v4.25.0...v4.25.1) (2026-06-04)

### Bug Fixes

* **prebuilt:** auto-fetch in CI; relax options gate ([#171](https://github.com/alandtse/CommonLibVR/issues/171)) ([a988eaa](https://github.com/alandtse/CommonLibVR/commit/a988eaac26746c93f19df2bb0bfd7736a6d6d6d5))

## [4.25.0](https://github.com/alandtse/CommonLibVR/compare/v4.24.0...v4.25.0) (2026-06-04)

### Features

* add hkpProcessCollisionInput + hkpAgent3ProcessInput ([#165](https://github.com/alandtse/CommonLibVR/issues/165)) ([5da20d8](https://github.com/alandtse/CommonLibVR/commit/5da20d8e70d8222f299d802fffae02f772646a55))

## [4.24.0](https://github.com/alandtse/CommonLibVR/compare/v4.23.0...v4.24.0) (2026-06-04)

### Features

* **build:** auto-fetch prebuilt CommonLib on clean release tags (cmake) ([#170](https://github.com/alandtse/CommonLibVR/issues/170)) ([47c49c2](https://github.com/alandtse/CommonLibVR/commit/47c49c20570017f51abd698fd6171b18fedfd3e1)), closes [#169](https://github.com/alandtse/CommonLibVR/issues/169)

## [4.23.0](https://github.com/alandtse/CommonLibVR/compare/v4.22.0...v4.23.0) (2026-06-04)

### Features

* **build:** auto-fetch prebuilt CommonLib on clean release tags (xmake) ([#169](https://github.com/alandtse/CommonLibVR/issues/169)) ([e6dea13](https://github.com/alandtse/CommonLibVR/commit/e6dea1319a21f2d8f0a0e051076275bc7f93b4e0)), closes [#167](https://github.com/alandtse/CommonLibVR/issues/167)

## [4.22.0](https://github.com/alandtse/CommonLibVR/compare/v4.21.1...v4.22.0) (2026-06-03)

### Features

* **build:** publish prebuilt static-library bundles for xmake consumers ([#167](https://github.com/alandtse/CommonLibVR/issues/167)) ([32e1826](https://github.com/alandtse/CommonLibVR/commit/32e182628ad14d00d1f5a64d6ab6c9ede8be2e97))

## [4.21.1](https://github.com/alandtse/CommonLibVR/compare/v4.21.0...v4.21.1) (2026-06-01)

### Bug Fixes

* **vr:** niskindata and bsgeometry runtime layouts ([#162](https://github.com/alandtse/CommonLibVR/issues/162)) ([2f53553](https://github.com/alandtse/CommonLibVR/commit/2f535530072827b8e8961f853232bec6b219ecff))

## [4.21.0](https://github.com/alandtse/CommonLibVR/compare/v4.20.0...v4.21.0) (2026-05-31)

### Features

* MessageBoxMenu API + LoadGameMissingContentCallBack ([#160](https://github.com/alandtse/CommonLibVR/issues/160)) ([bb2c5c0](https://github.com/alandtse/CommonLibVR/commit/bb2c5c0072811f4dd40b8fb172f7fe3d892b2730))

## [4.20.0](https://github.com/alandtse/CommonLibVR/compare/v4.19.0...v4.20.0) (2026-05-30)

### Features

* **navmesh:** name path-builder and navmesh-search class hierarchy ([#151](https://github.com/alandtse/CommonLibVR/issues/151)) ([d191aec](https://github.com/alandtse/CommonLibVR/commit/d191aec7babedbe62c37d1da938d2cf8ad188ae0))
* **PlayerCharacter:** name VR layout, AE direct access, and VRPlayerHandData ([#152](https://github.com/alandtse/CommonLibVR/issues/152)) ([70d898a](https://github.com/alandtse/CommonLibVR/commit/70d898a31c1232f3de7bd45005883c98674376e6))

### Bug Fixes

* MagicTarget offsets ([#157](https://github.com/alandtse/CommonLibVR/issues/157)) ([2bedea6](https://github.com/alandtse/CommonLibVR/commit/2bedea60fe6db3e7bfde5b1488a506ece07dd8bd))
* remove redundant hkMemoryRouter.cpp ([#156](https://github.com/alandtse/CommonLibVR/issues/156)) ([2091b97](https://github.com/alandtse/CommonLibVR/commit/2091b97620b6e9bc1402ca3e114f57146beab696))

## [4.19.0](https://github.com/alandtse/CommonLibVR/compare/v4.18.0...v4.19.0) (2026-05-29)

### Features

* **BSEffectShaderProperty:** name emittanceColor and render passes ([#154](https://github.com/alandtse/CommonLibVR/issues/154)) ([adcd35c](https://github.com/alandtse/CommonLibVR/commit/adcd35cbd1bbf14a61a0767a5f72bd04d952662f))

## [4.18.0](https://github.com/alandtse/CommonLibVR/compare/v4.17.1...v4.18.0) (2026-05-10)

### Features

* **BSShaderRenderTargets:** name VR slot 114 ([#150](https://github.com/alandtse/CommonLibVR/issues/150)) ([02565ab](https://github.com/alandtse/CommonLibVR/commit/02565ab9d01dd250745ab0894aedff6a288c2f2a))

## [4.17.1](https://github.com/alandtse/CommonLibVR/compare/v4.17.0...v4.17.1) (2026-05-08)

### Bug Fixes

* **BSShadowLight:** GetIsDirectionalLight return ([#149](https://github.com/alandtse/CommonLibVR/issues/149)) ([2a5c01b](https://github.com/alandtse/CommonLibVR/commit/2a5c01b614078de99d3fa832063fa5177ea6f217))

## [4.17.0](https://github.com/alandtse/CommonLibVR/compare/v4.16.0...v4.17.0) (2026-05-02)

### Features

* merge po3 ([529d8f2](https://github.com/alandtse/CommonLibVR/commit/529d8f27a218bcd6f8f02acf9a26b847d545cf9b))

### Bug Fixes

* Missing include in TutorialMenu.cpp ([34a6cec](https://github.com/alandtse/CommonLibVR/commit/34a6cecffce5abe5fcf5b36aab1339e7bd77d6bb))

## [4.16.0](https://github.com/alandtse/CommonLibVR/compare/v4.15.1...v4.16.0) (2026-05-02)

### Features

* **VR:** identify BSVRInterface/BSOpenVR vtable ([#148](https://github.com/alandtse/CommonLibVR/issues/148)) ([24f7c39](https://github.com/alandtse/CommonLibVR/commit/24f7c39b93600e83f35615bfc2ded3cb9b717910))

## [4.15.1](https://github.com/alandtse/CommonLibVR/compare/v4.15.0...v4.15.1) (2026-05-01)

### Bug Fixes

* add runtime data acessor for bssubindextrishape ([#147](https://github.com/alandtse/CommonLibVR/issues/147)) ([c3c3849](https://github.com/alandtse/CommonLibVR/commit/c3c3849900cb7604f71d6095799f75c88a403e4f))

## [4.15.0](https://github.com/alandtse/CommonLibVR/compare/v4.14.0...v4.15.0) (2026-04-27)

### Features

* add GetSettingRef accessor ([b5b6ed3](https://github.com/alandtse/CommonLibVR/commit/b5b6ed35a9c04fade3ee391054eda64c048e57e0))

## [4.14.0](https://github.com/alandtse/CommonLibVR/compare/v4.13.1...v4.14.0) (2026-04-12)

### Features

* add Actor::CalculateLOS ([#143](https://github.com/alandtse/CommonLibVR/issues/143)) ([04857f5](https://github.com/alandtse/CommonLibVR/commit/04857f53a5250d915ef9b8d9d20480be97e4c5eb))

## [4.13.1](https://github.com/alandtse/CommonLibVR/compare/v4.13.0...v4.13.1) (2026-04-12)

### Bug Fixes

* Main members ([#144](https://github.com/alandtse/CommonLibVR/issues/144)) ([4e8a9d5](https://github.com/alandtse/CommonLibVR/commit/4e8a9d585d5182e8b5293477c52b174793c7e1fe))

## [4.13.0](https://github.com/alandtse/CommonLibVR/compare/v4.12.0...v4.13.0) (2026-04-09)

### Features

* add re from enginefixes ng porting ([#142](https://github.com/alandtse/CommonLibVR/issues/142)) ([e4e8609](https://github.com/alandtse/CommonLibVR/commit/e4e8609af47c75045b7345434064edf42397975f))

### Bug Fixes

* handle includeLength<0 context hooks with correct public RIP ([#139](https://github.com/alandtse/CommonLibVR/issues/139)) ([01d2af7](https://github.com/alandtse/CommonLibVR/commit/01d2af79d2cf0f9b7fe2944213acdc06c8e6e9ac))
* **VR:** use atomics for lazy esl ([#141](https://github.com/alandtse/CommonLibVR/issues/141)) ([bbe0f49](https://github.com/alandtse/CommonLibVR/commit/bbe0f4911313a884e535d7d3bf45ed5ec4f0ba9d))

## [4.12.0](https://github.com/alandtse/CommonLibVR/compare/v4.11.0...v4.12.0) (2026-04-08)

### Features

* **VR:** allow lazy loading of esl datahandler ([#140](https://github.com/alandtse/CommonLibVR/issues/140)) ([7df3e9c](https://github.com/alandtse/CommonLibVR/commit/7df3e9cb88f4285fccc6b9342cef48b52055fa0f))

## [4.11.0](https://github.com/alandtse/CommonLibVR/compare/v4.10.0...v4.11.0) (2026-04-02)

### Features

* RE ImageSpaceManager and TESWaterSystem ([41fa218](https://github.com/alandtse/CommonLibVR/commit/41fa2184cd99c1676015c0afead70db1f450c9df))
* RE NavMesh ([bae6765](https://github.com/alandtse/CommonLibVR/commit/bae6765d340d07c30e0b2230d7c613e61f937e5f))

## [4.10.0](https://github.com/alandtse/CommonLibVR/compare/v4.9.0...v4.10.0) (2026-03-26)

### Features

* Improved NiPick a bit more, added helpful comments to some members ([bb18ccd](https://github.com/alandtse/CommonLibVR/commit/bb18ccdba4760b749a0bd7f6659e5495b6cfca38))
* merge po3 ([1160f62](https://github.com/alandtse/CommonLibVR/commit/1160f628e01c6db386071e8642c56add36fdd8c9))
* RE NiPick more ([a3829d4](https://github.com/alandtse/CommonLibVR/commit/a3829d497258bcbc90b8858fc2b5fb1d057ec549))

## [4.9.0](https://github.com/alandtse/CommonLibVR/compare/v4.8.2...v4.9.0) (2026-03-23)

### Features

* add contexthook ([90a8f2f](https://github.com/alandtse/CommonLibVR/commit/90a8f2fe590025ccfeee5a7e1d33c352ea1764d8))

## [4.8.2](https://github.com/alandtse/CommonLibVR/compare/v4.8.1...v4.8.2) (2026-03-22)

### Bug Fixes

* shadowscenenode multiruntime support ([f9734d9](https://github.com/alandtse/CommonLibVR/commit/f9734d9df06ac4b2c5bb069a17ca5081c882919b))

## [4.8.1](https://github.com/alandtse/CommonLibVR/compare/v4.8.0...v4.8.1) (2026-03-22)

### Bug Fixes

* **VR:** BSInputDevice offsets ([#135](https://github.com/alandtse/CommonLibVR/issues/135)) ([cf14a90](https://github.com/alandtse/CommonLibVR/commit/cf14a90c47c4f44b5b7874b11261a9feddda3965)), closes [#134](https://github.com/alandtse/CommonLibVR/issues/134) [#86](https://github.com/alandtse/CommonLibVR/issues/86)

## [4.8.0](https://github.com/alandtse/CommonLibVR/compare/v4.7.1...v4.8.0) (2026-03-19)

### Features

* add more RE for shadow rendering ([fcbbd51](https://github.com/alandtse/CommonLibVR/commit/fcbbd515fef472447e6b77e06a53453529e1c322))

## [4.7.1](https://github.com/alandtse/CommonLibVR/compare/v4.7.0...v4.7.1) (2026-03-15)

### Bug Fixes

* **VR:** update ShadowmapDescriptor ([1ba6ce7](https://github.com/alandtse/CommonLibVR/commit/1ba6ce7e5cd9695c3027e0907e42e445027a89f9))

## [4.7.0](https://github.com/alandtse/CommonLibVR/compare/v4.6.1...v4.7.0) (2026-03-12)

### Features

* add NiSourceTexture::resourceStream ([e34303c](https://github.com/alandtse/CommonLibVR/commit/e34303c7a88e2065d4da475f208c776e8be79500))

## [4.6.1](https://github.com/alandtse/CommonLibVR/compare/v4.6.0...v4.6.1) (2026-03-06)

### Bug Fixes

* BSShader, Renderer, RendererShadowState ([9cf0f72](https://github.com/alandtse/CommonLibVR/commit/9cf0f72222664d1a6d9d131196cd93e3df91081d))

## [4.6.0](https://github.com/alandtse/CommonLibVR/compare/v4.5.1...v4.6.0) (2026-03-06)

### Features

* add hkaSkeleton, hkaBone, and BSFlattenedBoneTree classes ([86d00ed](https://github.com/alandtse/CommonLibVR/commit/86d00ed7009176e536543aceb871b48305a150b6))
* add hkLocalFrame classes and hkaSkeleton destructor ([1b9e5ce](https://github.com/alandtse/CommonLibVR/commit/1b9e5ceff16c9866aaf72503ccbd24e544dfda26))
* add hkLocalFrame headers to Skyrim.h (woops) ([3e5675c](https://github.com/alandtse/CommonLibVR/commit/3e5675c5933c75116a6f4341cc0fe056d6409a06))
* merge po3 ([a57a760](https://github.com/alandtse/CommonLibVR/commit/a57a760c4b4ad970c567261afd2c0753f67daeb9))

## [4.5.1](https://github.com/alandtse/CommonLibVR/compare/v4.5.0...v4.5.1) (2026-03-05)

### Bug Fixes

* **VR:** light Accumulate signature ([9ce75a5](https://github.com/alandtse/CommonLibVR/commit/9ce75a538af8990d6f2b02304cbb58540fb77a4c))
* **VR:** NiCamera RE ([00b0142](https://github.com/alandtse/CommonLibVR/commit/00b01426962634a98f5f0044aa1dd1a9141b6fc9))

## [4.5.0](https://github.com/alandtse/CommonLibVR/compare/v4.4.0...v4.5.0) (2026-03-03)

### Features

* update BSStorage, IVMSaveLoadInterface, VM ([7275c85](https://github.com/alandtse/CommonLibVR/commit/7275c852736683f2ceab9d47f7a50adf8f295293))

### Bug Fixes

* accumulate signature ([c02cf2a](https://github.com/alandtse/CommonLibVR/commit/c02cf2a997b324dc78cfa9c60630b6224c576554))

## [4.4.0](https://github.com/alandtse/CommonLibVR/compare/v4.3.0...v4.4.0) (2026-02-24)

### Features

* sync with max-su-2019 ([#124](https://github.com/alandtse/CommonLibVR/issues/124)) ([31c5709](https://github.com/alandtse/CommonLibVR/commit/31c570903da426e87f3180d4d0eb6edf4db3f047))

## [4.3.0](https://github.com/alandtse/CommonLibVR/compare/v4.2.0...v4.3.0) (2026-02-22)

### Features

* merge po3 ([d3e2a39](https://github.com/alandtse/CommonLibVR/commit/d3e2a3931bd7119932b86e633b18d9b44561626b))

## [4.2.0](https://github.com/alandtse/CommonLibVR/compare/v4.1.3...v4.2.0) (2026-02-05)

### Features

* sync with po3 ([61e5172](https://github.com/alandtse/CommonLibVR/commit/61e51729a2f793c86ba85b2b4b8545aeeebc769e))

## [4.1.3](https://github.com/alandtse/CommonLibVR/compare/v4.1.2...v4.1.3) (2026-01-28)

### Bug Fixes

* GetActiveEffectList and Actor inheritance([#117](https://github.com/alandtse/CommonLibVR/issues/117)) ([f039dcf](https://github.com/alandtse/CommonLibVR/commit/f039dcf97d2e6d0fa7bffd8f1f71f137749ea6df))

## [4.1.2](https://github.com/alandtse/CommonLibVR/compare/v4.1.1...v4.1.2) (2026-01-26)

### Bug Fixes

* **xmake:** Add preprocessor flag ([#116](https://github.com/alandtse/CommonLibVR/issues/116)) ([ad86065](https://github.com/alandtse/CommonLibVR/commit/ad8606599fc7347c9cccefe2da75f9d1ebb4ff20))

## [4.1.1](https://github.com/alandtse/CommonLibVR/compare/v4.1.0...v4.1.1) (2026-01-25)

### Bug Fixes

* remove deprecated Actor::GetRider ([cd43719](https://github.com/alandtse/CommonLibVR/commit/cd437192789620935eb8652bb39b89e915a92959))

## [4.1.0](https://github.com/alandtse/CommonLibVR/compare/v4.0.0...v4.1.0) (2026-01-25)

### Features

* **VR:** add GetActiveEffectList shim ([#115](https://github.com/alandtse/CommonLibVR/issues/115)) ([7450dcf](https://github.com/alandtse/CommonLibVR/commit/7450dcfb37f7ba68043fe3833fdbfba97f3fd489))

## [4.0.0](https://github.com/alandtse/CommonLibVR/compare/v3.7.0...v4.0.0) (2026-01-24)

### ⚠ BREAKING CHANGES

* Fixed incorrect macro usage in State.h that caused VR to use wrong offset (0x58 instead of 0x60).

The commit 1fc569596 incorrectly used RUNTIME_DATA_ACCESSOR_VERSIONED instead of
RUNTIME_MEMBER_ACCESSOR_VERSIONED for State::GetRuntimeData(). This caused VR builds
to access data at the wrong memory offset, leading to crashes.

This is marked as breaking to signify the fork from upstream CommonLibSSE-NG with
critical VR fixes applied.

### Features

* `REX` ([cd17f79](https://github.com/alandtse/CommonLibVR/commit/cd17f79a030de4d35e0d890f2358cfcb79674d81))
* `REX` ([29b9ca1](https://github.com/alandtse/CommonLibVR/commit/29b9ca1ff4ef76e3ea5845da4fb80071be72f8b3))
* `SerializationInterface` ([fcbf923](https://github.com/alandtse/CommonLibVR/commit/fcbf923552073182340fcf12681b8b771bd05d61))
* `SerializationInterface` ([323dfa9](https://github.com/alandtse/CommonLibVR/commit/323dfa9ae968e857c2513a4c0cdfc86e5cad7ccd))
* actor funcs ([651afe9](https://github.com/alandtse/CommonLibVR/commit/651afe978f7fd4616b5d66eb57d2ba3ee01f9c87))
* Add `KEEP_FOR_RE` macro to CLIB-VR ([#26](https://github.com/alandtse/CommonLibVR/issues/26)) ([06182ef](https://github.com/alandtse/CommonLibVR/commit/06182ef6913131eb477a6dbf92b4c97b7f446a4a))
* add 1.5.97 IDs if possible ([5655a1a](https://github.com/alandtse/CommonLibVR/commit/5655a1af859478470b24ad05a2ecd6c706525ba2))
* add arrestTarget to AIProcess ([f080217](https://github.com/alandtse/CommonLibVR/commit/f080217bc29f98063f824261d78cae9a29d8ca78))
* add BSGraphics::State::SetCameraData function ([8c8780b](https://github.com/alandtse/CommonLibVR/commit/8c8780b6d78c06e882cb34060d88e197a7008fe1))
* add BSOpenVR::GetCleanIVROverlay ([24bd3ac](https://github.com/alandtse/CommonLibVR/commit/24bd3ac4f53b16af9a0741cf5bdfe3089d5774d5))
* add BSOpenVR::GetRenderTargetSize ([8726ee9](https://github.com/alandtse/CommonLibVR/commit/8726ee9dea1bb57b1e22bfa7fd033467e2391825))
* add CreateDuplicateForm param ([3531be6](https://github.com/alandtse/CommonLibVR/commit/3531be6ab759812cb970d223e466817dc786157f))
* add defines to CMakeLists ([c679be1](https://github.com/alandtse/CommonLibVR/commit/c679be1b674f4c7d7b5dc172c2dcf5085d68b7b8))
* add formatters for NiColor and NiColorA ([2987d13](https://github.com/alandtse/CommonLibVR/commit/2987d13270710db75b0cb99c7f75fa228887a398))
* add GetBodyImpl() ([7880df5](https://github.com/alandtse/CommonLibVR/commit/7880df58607aa0327789c9b2df716ec32ed13be0))
* add getters for BSShaderProperty ([cd3362a](https://github.com/alandtse/CommonLibVR/commit/cd3362a875628d808df242d447f0e22bdea56d45))
* add initial skyrimvresl support ([ad83b61](https://github.com/alandtse/CommonLibVR/commit/ad83b610df60bae67e13a1d1cbeb26d7ed197b9b))
* add initial skyrimvresl support ([fe699b1](https://github.com/alandtse/CommonLibVR/commit/fe699b180597b36d9914c0e88ff664ac33679f60))
* add missing story manager events ([560429c](https://github.com/alandtse/CommonLibVR/commit/560429c23f0b6f3fa8287f34ab6b7285226d43c6))
* add nipoint3 fmt ([4c552f8](https://github.com/alandtse/CommonLibVR/commit/4c552f8bd8015c651968283ee130e45b34854b07))
* add opt in to require minimal VR address lib version ([#48](https://github.com/alandtse/CommonLibVR/issues/48)) ([6b0750a](https://github.com/alandtse/CommonLibVR/commit/6b0750aa6c991b2f6b26b46033e0e51a655c824e))
* add opt in to require minimal VR address lib version ([#48](https://github.com/alandtse/CommonLibVR/issues/48)) ([#50](https://github.com/alandtse/CommonLibVR/issues/50)) ([735fa6d](https://github.com/alandtse/CommonLibVR/commit/735fa6dae8ec72966ee02673dd689c6516d49f71))
* add options to CMakeLists ([cf2128c](https://github.com/alandtse/CommonLibVR/commit/cf2128cff50a07e533d84cb267fb9a503fbd1863))
* add RE for some shader properties, utility shader and shader emitters ([4a90d92](https://github.com/alandtse/CommonLibVR/commit/4a90d92702d8bdc455c2b16e447d7940ab9eb3ca))
* add runtime HUD_MESSAGE_TYPE getters ([e0c1da7](https://github.com/alandtse/CommonLibVR/commit/e0c1da776dc3d0be0d41dcf70f3d788315e61f69))
* add SelectedRefHandle address for 1130 ([97b7f3c](https://github.com/alandtse/CommonLibVR/commit/97b7f3cf35f0a3858148cc0f0094064000391ad3))
* add Sky::IsDaytime ([8e237b5](https://github.com/alandtse/CommonLibVR/commit/8e237b5dfe2aaaf780b97dd61d6ca1c624d9e7a8))
* add some vtables ([990aa2c](https://github.com/alandtse/CommonLibVR/commit/990aa2c903abb4f3b992012b9f4616fac3f06f3c))
* add SSE 1170 ([c5d4f17](https://github.com/alandtse/CommonLibVR/commit/c5d4f170b7d37658d6988f201aaabaa973695e4a))
* add std::format specializations ([46b48f9](https://github.com/alandtse/CommonLibVR/commit/46b48f9ca601dcfec2046ed89bb113963561340b))
* add support for cs imgui ([cac175f](https://github.com/alandtse/CommonLibVR/commit/cac175fef91df22ae68f185040f093dae601add2))
* add support for plugin install and package ([13bd549](https://github.com/alandtse/CommonLibVR/commit/13bd5496df5ef969606883c9e54b53e83f6f0041))
* add terrain RE ([b944c26](https://github.com/alandtse/CommonLibVR/commit/b944c268414dd714a03dc54ab4a9b43eaa442a2a))
* add total member for NiFile ([c96f770](https://github.com/alandtse/CommonLibVR/commit/c96f770fc920864696e7d1524ce5c43c3b829fd0))
* add total member for NiFile ([6599897](https://github.com/alandtse/CommonLibVR/commit/6599897791e500d3a27c3c98b3d0b1a39f8e2bdc))
* add Vector3 fmt ([771a38a](https://github.com/alandtse/CommonLibVR/commit/771a38ae5510ac9cabd2be1b2d613ad756bd7d94))
* add verifying safe_write and safe_fill ([922ea16](https://github.com/alandtse/CommonLibVR/commit/922ea16222102251a2ab2d9143344526012189fc))
* add VR Bow State RE ([#46](https://github.com/alandtse/CommonLibVR/issues/46)) ([8e2e2fd](https://github.com/alandtse/CommonLibVR/commit/8e2e2fd8371ada5066215ca80aa4d5c4da06fb9d))
* Add VR Bow State RE ([#47](https://github.com/alandtse/CommonLibVR/issues/47)) ([2afe3d5](https://github.com/alandtse/CommonLibVR/commit/2afe3d5c56b17cf4e06612a316a5548c367d2769))
* add vr HUD_MESSAGE_TYPE ([9558939](https://github.com/alandtse/CommonLibVR/commit/9558939c7e748be3505a7bdad6ed3163417753c9))
* add vr HUD_MESSAGE_TYPE ([e09c17c](https://github.com/alandtse/CommonLibVR/commit/e09c17c33f6739492d4f1fc82fcd61bb76c08f9a))
* Additions for PBR. ([0d00e82](https://github.com/alandtse/CommonLibVR/commit/0d00e8275247e13fedca98d4a717ad2c7ed6a36e))
* BehaviourGraph activeNodes data. ([629a21f](https://github.com/alandtse/CommonLibVR/commit/629a21fe019ca567dd2a2caf023bc6a5136d7994))
* better handling of toml paths ([abce9f6](https://github.com/alandtse/CommonLibVR/commit/abce9f6bbad0610d36d02a8366cebc7f26d9cb98))
* bhkRigidBodyT ([cd83eb5](https://github.com/alandtse/CommonLibVR/commit/cd83eb52bcd4d930434838fe9c414d31640e3fe3))
* BSComputeShader and some improvements for BSImagespaceSahder. ([8938850](https://github.com/alandtse/CommonLibVR/commit/8938850441f46d1a5db5e606e6d327ee8b3e0709))
* BSImagespaceShader RE. ([73f288f](https://github.com/alandtse/CommonLibVR/commit/73f288fc13737f4f224bbbcb4065e7e05e91ccf6))
* change ShaderFlags to stl:enumeration ([2cce664](https://github.com/alandtse/CommonLibVR/commit/2cce664040e9338130ee4a51f87a2a1b6cba9f15))
* combat stuff ([9f67e4b](https://github.com/alandtse/CommonLibVR/commit/9f67e4b91d698e8591cb71dfd5fab8159e9c6b4d))
* convert stl::enumeration to REX::EnumSet ([7973641](https://github.com/alandtse/CommonLibVR/commit/797364141a3b2791392e6ce5399acb6039426438))
* don't build by default when subproject ([d01ae9b](https://github.com/alandtse/CommonLibVR/commit/d01ae9bb8127f106d29214bb1b62b7bf3a6ca7c8))
* even more combat RE ([ed7e087](https://github.com/alandtse/CommonLibVR/commit/ed7e087aa4501481ba23e3ba0707a8dec68ac273))
* expose VRcompiledFileCollection ([6089216](https://github.com/alandtse/CommonLibVR/commit/6089216a56af68f4527932ec96bf2f76ac864346))
* improve settings ([ebfda8b](https://github.com/alandtse/CommonLibVR/commit/ebfda8b7d4e085dbeb6f028286fa3c217826e019))
* inline all offsets and remove Offsets.h ([9f44259](https://github.com/alandtse/CommonLibVR/commit/9f44259eed6696b712a9290d9100572417c323af))
* make log default to true ([673d3da](https://github.com/alandtse/CommonLibVR/commit/673d3daee663eeae525834bb82cb5f6fde2143c2))
* migrate to toml11, add toml saving ([04d5a27](https://github.com/alandtse/CommonLibVR/commit/04d5a27b9cd8784b0563e193010068ec1ca353df))
* misc ([a371f83](https://github.com/alandtse/CommonLibVR/commit/a371f83d02be628b96de22d2e792c8c86169088d))
* misc ([93d73f1](https://github.com/alandtse/CommonLibVR/commit/93d73f18d24105067c5f5fbdf5e206b6539a6928))
* misc RE ([80bea41](https://github.com/alandtse/CommonLibVR/commit/80bea4161ee58fe3b0738ecd9f217cd3ee6cae80))
* misc RE ([2fa9e3c](https://github.com/alandtse/CommonLibVR/commit/2fa9e3cbb2182712640a8f65301aa77c2aa99065))
* misc RE ([97f711a](https://github.com/alandtse/CommonLibVR/commit/97f711a28c59b4b61a68c87dcbe2fd3f92fc11f7))
* Missing CameraStates. ([24537fb](https://github.com/alandtse/CommonLibVR/commit/24537fb74c3f4453d8a9ee85e8c9e6af35a75182))
* more ([978b93e](https://github.com/alandtse/CommonLibVR/commit/978b93e1abe60a809ff95bb0258dc20859e77f17))
* more combat ([baf0b07](https://github.com/alandtse/CommonLibVR/commit/baf0b074a8ef5324bf2cc127e3f2f90dd8cf68f9))
* more misc stuff ([060ab3f](https://github.com/alandtse/CommonLibVR/commit/060ab3f099874d845bad1456d9120d04cd93e296))
* more stuff ([8c2de4a](https://github.com/alandtse/CommonLibVR/commit/8c2de4aca4bc6703d85637537a027f82fef9c2e2))
* port api helpers from commonlibf4 ([692f213](https://github.com/alandtse/CommonLibVR/commit/692f213d79a2049fa7b1ad7dc46d47bf06ac8416))
* portals stuff RE. ([677e337](https://github.com/alandtse/CommonLibVR/commit/677e337d1f2473d112eaa44b335878977af2fec0))
* portals stuff RE. ([1ac5d9d](https://github.com/alandtse/CommonLibVR/commit/1ac5d9d12ca828300194be193b974818d208816c))
* RE BSOpenVR ([#22](https://github.com/alandtse/CommonLibVR/issues/22)) ([759b592](https://github.com/alandtse/CommonLibVR/commit/759b592de73f05cfac229bdbb03bf034aa66c1d2))
* RE BSOpenVR ([#45](https://github.com/alandtse/CommonLibVR/issues/45)) ([56938a9](https://github.com/alandtse/CommonLibVR/commit/56938a9cd74d8d76661dace91e373eef0418e966))
* re COpenVRContext ([ee8cd57](https://github.com/alandtse/CommonLibVR/commit/ee8cd57747630b8dd1059bd67f10d3ff9439d142))
* RE ImageSpaceManager rect members ([0acb02b](https://github.com/alandtse/CommonLibVR/commit/0acb02b7e09a63cf063dfb6a731c604969b9f593))
* RE NiPick ([711bae5](https://github.com/alandtse/CommonLibVR/commit/711bae55f0fe702992aba1c781b3e602a615fcf4))
* RE NiTriShape ([e906fbd](https://github.com/alandtse/CommonLibVR/commit/e906fbda7cfdbbef1c30935083a006cf3f48991a))
* Relocation::write_func ([76e826d](https://github.com/alandtse/CommonLibVR/commit/76e826dc759b95eed50f6c1b57f14a82b1a355b4))
* remove `stl::enumeration` ([37210f9](https://github.com/alandtse/CommonLibVR/commit/37210f94209f4fffc70a50ad3d4db933b367ab53))
* REX json impl ([5e597e8](https://github.com/alandtse/CommonLibVR/commit/5e597e86f93da31275781bc4b0dcc553dc441b72))
* REX: initial ini, toml support ([317481b](https://github.com/alandtse/CommonLibVR/commit/317481ba152f21fcc2cb120df4580b1016d51d33))
* separate REX defs; ini, toml, and json work ([cc0fe3c](https://github.com/alandtse/CommonLibVR/commit/cc0fe3cb1179ee9152387775b12e70cb676c49d3))
* shadow lights RE. ([c679dd8](https://github.com/alandtse/CommonLibVR/commit/c679dd8ecf72eb51a96a1d046d4d28d72dc014b4))
* simplify formatter's ([dcc6022](https://github.com/alandtse/CommonLibVR/commit/dcc6022f0950a31d2294228839d9bbe300b29562))
* swap renderTargets to use RENDER_TARGET ([0b92b1a](https://github.com/alandtse/CommonLibVR/commit/0b92b1aad79c22b9a0620c4bdd244e9f4ad94fea))
* terrain system, tesfile, console RE ([#87](https://github.com/alandtse/CommonLibVR/issues/87)) ([801ec29](https://github.com/alandtse/CommonLibVR/commit/801ec29d8dd19c553bafc14f77853dbe5cb5acb3))
* use `REX::EnumSet` + clang format ([163a507](https://github.com/alandtse/CommonLibVR/commit/163a507d947d45493aed684c24cf37069ba04266))
* **VR:** add bsshadowlight RE ([4833031](https://github.com/alandtse/CommonLibVR/commit/48330316d24baf2411577bcbb2c779e177c997ba))
* **VR:** add missing ISCopyDepthBuffer_DR ([f343b8c](https://github.com/alandtse/CommonLibVR/commit/f343b8cf75cace4ff942ef744ea34c406aa7f8e2))
* **VR:** add packed ImageSpaceEffectEnum ([d50cd96](https://github.com/alandtse/CommonLibVR/commit/d50cd96b8016a5ecf89c744abe860bfb0e23e98c))
* **VR:** add rendertargets ([784614c](https://github.com/alandtse/CommonLibVR/commit/784614c735040dde053ab5a9cd02f66ddbd40144))

### Bug Fixes

* add file nullptr check ([543c8e9](https://github.com/alandtse/CommonLibVR/commit/543c8e99ddea94cf109968e8f0839862f5e516a9)), closes [#9](https://github.com/alandtse/CommonLibVR/issues/9)
* add getters to BSShadowDirectionalLight ([#81](https://github.com/alandtse/CommonLibVR/issues/81)) ([379af33](https://github.com/alandtse/CommonLibVR/commit/379af33c1f391ed0e87da009044dedf20b030683))
* add includes, minor tweaks ([1b8dc45](https://github.com/alandtse/CommonLibVR/commit/1b8dc45fb0a13a0851571f7a57d4377232848f5f))
* add missing a_userEvent parameter to AddButtonEvent ([794e002](https://github.com/alandtse/CommonLibVR/commit/794e002091e1b8ee084ad3d4f2be3679111652c2))
* add missing BSShaderProperty funcs ([#58](https://github.com/alandtse/CommonLibVR/issues/58)) ([2f0735a](https://github.com/alandtse/CommonLibVR/commit/2f0735ad57b5cdbbfd427ce07ef92ca4f0249fc2))
* add missing ExtraLevCreaModifier destructor implementation ([53e7de3](https://github.com/alandtse/CommonLibVR/commit/53e7de3d3d03466f0c70de86903830191c54ba9b))
* add missing GetRuntimeData accessor to FaderMenu ([8f5cd17](https://github.com/alandtse/CommonLibVR/commit/8f5cd175b8e1f899732f38031003e79b3ec2e2a7))
* add missing handler ([4a4ffb9](https://github.com/alandtse/CommonLibVR/commit/4a4ffb96a6ef6856c53f3c51074c8fb83e7c14f0))
* add some runtime protection and fix some possible crashes ([d8cd383](https://github.com/alandtse/CommonLibVR/commit/d8cd38319725f8e0f312f146935a9c3730f75ce2))
* added WMR controller values to INPUT_DEVICE enum ([9b55449](https://github.com/alandtse/CommonLibVR/commit/9b554497a73312512f47c1c799d76bdd224046db))
* added WMR controller values to INPUT_DEVICE enum ([618db16](https://github.com/alandtse/CommonLibVR/commit/618db16f21d2ea4b99e2ff9940ff9bbe0240380f))
* adjust TESForm Recordflag enum ([21c1c39](https://github.com/alandtse/CommonLibVR/commit/21c1c3976998c584481f3a77ba62880355de2879))
* AE relocation ID for BGSFootstepManager::GetSingleton() ([#76](https://github.com/alandtse/CommonLibVR/issues/76)) ([52f49e8](https://github.com/alandtse/CommonLibVR/commit/52f49e8b8c01eed4a35e2b02b0d435c27e3cd217))
* BGSDefaultObjectManager::GetObject lookup failure ([#98](https://github.com/alandtse/CommonLibVR/issues/98)) ([c41cdb7](https://github.com/alandtse/CommonLibVR/commit/c41cdb7a16d90e061a2fae963d4d7eab70717bf4))
* BSSmallBlockAllocator.h ([#88](https://github.com/alandtse/CommonLibVR/issues/88)) ([8319090](https://github.com/alandtse/CommonLibVR/commit/8319090b0db4a9de6ffd920d16cdcec9a6cb769d))
* BSSmallBlockAllocator.h ([#89](https://github.com/alandtse/CommonLibVR/issues/89)) ([2c21b06](https://github.com/alandtse/CommonLibVR/commit/2c21b06f0222ba1a0947ee07b613ac652ee26b54))
* build and follow sse naming standard ([b191316](https://github.com/alandtse/CommonLibVR/commit/b19131697b9ffaa6e9c12f0b9df00349d50323e8))
* ButtonEvent inheritence ([7ce496a](https://github.com/alandtse/CommonLibVR/commit/7ce496a90b09e3e0e47b062a4fc954a972613cc7))
* camera states ([8a01918](https://github.com/alandtse/CommonLibVR/commit/8a0191840cb9b008aff2b5733da0419a3c74cad9))
* clang-cl ([65b9e19](https://github.com/alandtse/CommonLibVR/commit/65b9e1981d31e1afe1f01c49579c2391d0d5806e))
* clang-cl warnings ([#83](https://github.com/alandtse/CommonLibVR/issues/83)) ([6f2b8f6](https://github.com/alandtse/CommonLibVR/commit/6f2b8f699121714f6a96cd0f3d87576c2a5e00f8))
* clarify LocalMapCullingProcess cross-VR size assertion ([9228685](https://github.com/alandtse/CommonLibVR/commit/9228685cf7fce73f9d791aa969cba5bf53783724)), closes [#107](https://github.com/alandtse/CommonLibVR/issues/107)
* consistency ([af39065](https://github.com/alandtse/CommonLibVR/commit/af3906508198c355c614a7ce7edda6de63130b15))
* correct BSTimer size and Explosion members ([957c3b0](https://github.com/alandtse/CommonLibVR/commit/957c3b00d9237cd1010c5853ac838a09cdcb7268))
* correct control map AE version comparison ([#32](https://github.com/alandtse/CommonLibVR/issues/32)) ([a5859e4](https://github.com/alandtse/CommonLibVR/commit/a5859e42cbd83421527b5816054e346a78d52411))
* correct RUNTIME_DATA_ACCESSOR macro for State.h GetRuntimeData ([c1e2ef8](https://github.com/alandtse/CommonLibVR/commit/c1e2ef8ecfea7510e06131de69b22a5cda526d34))
* correct vrContext ([162c035](https://github.com/alandtse/CommonLibVR/commit/162c035f239a27e4ae76b4fb5c093569bacf56c5))
* disable REX toml Save functions ([e0d9e73](https://github.com/alandtse/CommonLibVR/commit/e0d9e739b427bf2c188827196a2bd7285676cfae))
* enable conforming preprocessor for STATIC_ASSERT_SIZE macro ([113c400](https://github.com/alandtse/CommonLibVR/commit/113c400d6cacf4605feb1b421a88cf2158c2e271))
* Fix `HUDMenu` name ([#61](https://github.com/alandtse/CommonLibVR/issues/61)) ([1fe0613](https://github.com/alandtse/CommonLibVR/commit/1fe061326d8875603b22d8d014d72abbd5368cac))
* fix 1130 offsets and flatrim config ([05d81a1](https://github.com/alandtse/CommonLibVR/commit/05d81a13693652bf63bd34fc6efd994a0d6644db))
* fix ActorMagicCaster::Update offset ([#75](https://github.com/alandtse/CommonLibVR/issues/75)) ([943c12e](https://github.com/alandtse/CommonLibVR/commit/943c12e7a5c8ba05b4867c568cb51022fe8e8530))
* fix ae ID ([#80](https://github.com/alandtse/CommonLibVR/issues/80)) ([539d4ce](https://github.com/alandtse/CommonLibVR/commit/539d4ce50969e8d23f4d507a7bc3dd955a4de93f))
* fix assignment of VRcompiledFileCollection ([21ef754](https://github.com/alandtse/CommonLibVR/commit/21ef754b4837a027f5a2b3c9879b75886dce721d))
* fix bad offset for VR NiAVObject userData ([a89eeb9](https://github.com/alandtse/CommonLibVR/commit/a89eeb96b1375dcdff2e0c0ed05eb4b505689e90))
* fix BGSDefaultObjectManager array iteration ([dfedc5e](https://github.com/alandtse/CommonLibVR/commit/dfedc5e3beef8703c1ad92c250a758d47345fa8b))
* fix BSGraphics::Renderer for AE1130 ([738afc4](https://github.com/alandtse/CommonLibVR/commit/738afc457fdeba050ce328f15225aa3cde674187))
* fix bsinputeventqueue static_asserts ([9341642](https://github.com/alandtse/CommonLibVR/commit/9341642fa25412cff407f4215686460f85868876))
* fix BSPCGamepadDeviceHandler runtime offsets ([e840bca](https://github.com/alandtse/CommonLibVR/commit/e840bca8fe345242ccfcef0b3ee7b0b3fe5028aa))
* fix BSShaderMaterial memory allocation ([a537473](https://github.com/alandtse/CommonLibVR/commit/a53747388e051060f3cbbf3e4a1e53049fb89fc1))
* fix BSTriShape runtime offsets ([e11ac6e](https://github.com/alandtse/CommonLibVR/commit/e11ac6e9d892c9d39857c477120aeb56fe6feaca))
* fix check for successful ID mapping ([#69](https://github.com/alandtse/CommonLibVR/issues/69)) ([4aac68c](https://github.com/alandtse/CommonLibVR/commit/4aac68cf2c8277be26975eafb22d1e1b947abc5a))
* fix compilation error ([3936bcb](https://github.com/alandtse/CommonLibVR/commit/3936bcb8cb2d97fad006597b5058c908aa7a036c))
* fix compilation error ([99f0393](https://github.com/alandtse/CommonLibVR/commit/99f03932f7451f23add1b54b8bf940074fe3700d))
* fix compilation errors ([9214fe7](https://github.com/alandtse/CommonLibVR/commit/9214fe709d78a1fedcc711b71ca37637378a1d40))
* fix compile errors ([5810743](https://github.com/alandtse/CommonLibVR/commit/581074333616630eae3318df4fbfaf59919066c1))
* fix compile errors ([612bf3d](https://github.com/alandtse/CommonLibVR/commit/612bf3d1a7eb0cc05029ee5d0eba3301b91e1c74))
* fix compile errors ([#63](https://github.com/alandtse/CommonLibVR/issues/63)) ([853cd7a](https://github.com/alandtse/CommonLibVR/commit/853cd7ae01113fb36850ba8a8c1635a34cc6fb81))
* fix ControlMap singleton ID ([9646bdb](https://github.com/alandtse/CommonLibVR/commit/9646bdb42a02ad8dc2d58c894013693a84ec2cc3))
* fix CTD on WorldSpaceMenu ([befa2de](https://github.com/alandtse/CommonLibVR/commit/befa2dec6e010cd608866331c5a60dedcc2d2026))
* fix exclusive build for FLAT or VR ([#57](https://github.com/alandtse/CommonLibVR/issues/57)) ([2a0f382](https://github.com/alandtse/CommonLibVR/commit/2a0f382515b27b0b7e433e28ee163679b10b9f68))
* fix fmt compile errors ([5949aa0](https://github.com/alandtse/CommonLibVR/commit/5949aa0542d0d8b7a2b564691de6923a47732e9a))
* fix location of vr alphaBlendModeExtra ([b17ee0a](https://github.com/alandtse/CommonLibVR/commit/b17ee0a896cb4235a44060b071fbb5f1a7ee34a5))
* fix logger directory for VR ([054e1e2](https://github.com/alandtse/CommonLibVR/commit/054e1e20b2a26ffa488e96bbc7862fab19ad4623))
* fix MapMenu getters ([#60](https://github.com/alandtse/CommonLibVR/issues/60)) ([34b59a3](https://github.com/alandtse/CommonLibVR/commit/34b59a398ca7e84c247d09712b77e780e4b0b40e))
* fix NiParticle runtime offsets for VR ([e3b7990](https://github.com/alandtse/CommonLibVR/commit/e3b7990827c3fe18b2f75921c2aafa59cb38ce2c))
* fix NPE in TypeInfo.cpp ([a62791c](https://github.com/alandtse/CommonLibVR/commit/a62791cbcb68bd796b303ae7d1a25829d49c6b12))
* fix offset for VR Player Runtime Data ([#85](https://github.com/alandtse/CommonLibVR/issues/85)) ([394b105](https://github.com/alandtse/CommonLibVR/commit/394b105e0ab1dbc249d9e848904118c04c125099))
* fix player struct alignment for AE ([#52](https://github.com/alandtse/CommonLibVR/issues/52)) ([9704d50](https://github.com/alandtse/CommonLibVR/commit/9704d50be5b5841541beaeaf9d615993c4a494db))
* fix playerCamera ([8b55358](https://github.com/alandtse/CommonLibVR/commit/8b553586220d842358059a34b2de8bdcc7d6a1e7))
* fix playercharacter and controlmap offsets ([cab9f74](https://github.com/alandtse/CommonLibVR/commit/cab9f743fe5a5c70db3ca9b1857ec079738b5ffa))
* fix PlayerCharacter inheritence and sizes ([c836485](https://github.com/alandtse/CommonLibVR/commit/c83648537df2beb4dd9649aa9817094ad3104cb5))
* fix PlayerCharacter::ByCharGenFlag enum size ([2637cd2](https://github.com/alandtse/CommonLibVR/commit/2637cd2f22ce40fec807406593363c37be3bcf3a))
* fix potential symbol conflict ([360f646](https://github.com/alandtse/CommonLibVR/commit/360f6463ed78c62678981a3494c5a3617535a466))
* fix relid regressions from merge ([c0c5131](https://github.com/alandtse/CommonLibVR/commit/c0c5131d6f5a70751cd972170e968ebde03684c1))
* fix renderer offsets ([6ccb57a](https://github.com/alandtse/CommonLibVR/commit/6ccb57a73fe025d441b1ed3c382710dd1fca2f4e))
* fix return path compile error ([e6eadfc](https://github.com/alandtse/CommonLibVR/commit/e6eadfc65fab424fb4b239c63eb8dfb930080943))
* fix runtime offsets for BSShadowLight ([c40cf40](https://github.com/alandtse/CommonLibVR/commit/c40cf40c464ad8a644175f131a06ceba3ea44ba2))
* fix runtime offsets for NiParticles ([1fab24c](https://github.com/alandtse/CommonLibVR/commit/1fab24cf7cdbfc7dd97f456f9ae464531b100f8c))
* fix skyrimvresl VRcompiledFileCollection ([0dc0343](https://github.com/alandtse/CommonLibVR/commit/0dc0343a70b46ef4815d8f03c2e493180575a0ac))
* fix support for fmt10 ([2b3e1f6](https://github.com/alandtse/CommonLibVR/commit/2b3e1f63e438f2cc0effdf207863edc7e12dc9f3))
* fix vfunc indexing for Flatrim ([d970ed2](https://github.com/alandtse/CommonLibVR/commit/d970ed21ea09ce80e34103fab0683457ef3ecdf6))
* fix virtual functions for VR ([fcf1b4c](https://github.com/alandtse/CommonLibVR/commit/fcf1b4c777aa732ae68f92e8cd0c88b7fd39ac9f))
* fix VR module detection lost during qudix refactor ([cf9a3b8](https://github.com/alandtse/CommonLibVR/commit/cf9a3b803bef6f6d07e5abc28af41b9c0e14f333))
* fix weather types ([a9bc9fe](https://github.com/alandtse/CommonLibVR/commit/a9bc9fe07ed912aeb0319a6c1992392d720e5592))
* fix`InputContext::GetNumDeviceMappings()` ([#39](https://github.com/alandtse/CommonLibVR/issues/39)) ([285bccf](https://github.com/alandtse/CommonLibVR/commit/285bccffe7f10884940444a2f6ad079d921127bd))
* fixed setting constant buffers in VR. ([#64](https://github.com/alandtse/CommonLibVR/issues/64)) ([89bc8b4](https://github.com/alandtse/CommonLibVR/commit/89bc8b425555cf4e6e7ce1079e5f6bdeac969e97))
* fmt to std if format lib is defined ([#82](https://github.com/alandtse/CommonLibVR/issues/82)) ([2e8e84e](https://github.com/alandtse/CommonLibVR/commit/2e8e84ec0801dc50ef1a8b9afec62f2e606e48c5))
* global logger name is case sensitive ([2839cb7](https://github.com/alandtse/CommonLibVR/commit/2839cb701544b2794f1454fcac0449dfaec49144))
* include ([0abd01b](https://github.com/alandtse/CommonLibVR/commit/0abd01b103991733f379327c2d84432abb992766))
* includes ([1eb1bd2](https://github.com/alandtse/CommonLibVR/commit/1eb1bd2668c3678aa48489b86e38f6e30bf486b2))
* init-ing logger too early ([0b0c1f8](https://github.com/alandtse/CommonLibVR/commit/0b0c1f898268fb64116130d83aba4d52963282d9))
* make shadowstate utils VR compatible ([#56](https://github.com/alandtse/CommonLibVR/issues/56)) ([4fba153](https://github.com/alandtse/CommonLibVR/commit/4fba153e75fa2941ab72b5e6da9f280494f52cbd))
* make xmake rex options consistent ([02a517e](https://github.com/alandtse/CommonLibVR/commit/02a517e6eab53852b4031d5fe07d949d2dc4a747))
* **MenuCursor:** fix runtime data use ([c1a2059](https://github.com/alandtse/CommonLibVR/commit/c1a20597dd68ae2397290a2b7fb40e1a73b82aca))
* missing includes ([dc4c411](https://github.com/alandtse/CommonLibVR/commit/dc4c4113b7ec728b2f679ddc41f9dc827dc0a2e2))
* move includes ([6cc6761](https://github.com/alandtse/CommonLibVR/commit/6cc67610c74c906962766b761aaae45f4d68b2b5))
* move REL::Module::reset outside of testing definition ([#53](https://github.com/alandtse/CommonLibVR/issues/53)) ([93d8b8f](https://github.com/alandtse/CommonLibVR/commit/93d8b8f05ae8f49d3463708cdcbe003964b06149))
* move utils to correct place ([813dd0a](https://github.com/alandtse/CommonLibVR/commit/813dd0ac817bc16d83b9116dbb83f30a0ad0597b))
* move utils to correct place ([#59](https://github.com/alandtse/CommonLibVR/issues/59)) ([d4e2b1e](https://github.com/alandtse/CommonLibVR/commit/d4e2b1e396791440a37fefe3db584cc429429eb0))
* only allow default log if 1.6.x support is enabled ([c34f51e](https://github.com/alandtse/CommonLibVR/commit/c34f51e203d0881d0bdc08de44c3fd6ad9e2a2af))
* pass by reference ([0615cc7](https://github.com/alandtse/CommonLibVR/commit/0615cc70ef78a1aba3f93428573f8e5f74c2fd7a))
* proper handling for long toml paths ([c160aa5](https://github.com/alandtse/CommonLibVR/commit/c160aa5d315aaca5dedd58410cdf7af26cd5bfa8))
* RE ImageSpaceManager for VR ([0f756f0](https://github.com/alandtse/CommonLibVR/commit/0f756f04088d6ce9fd005ab60d460754014feb10))
* remove const from EMPTY by Nukem ([#96](https://github.com/alandtse/CommonLibVR/issues/96)) ([994077a](https://github.com/alandtse/CommonLibVR/commit/994077ae42219692c812171a8de5e5939b78aff1))
* remove duplicate func ([d9647e9](https://github.com/alandtse/CommonLibVR/commit/d9647e99cffa6f33655ab9665bab93429bb8380a))
* remove temp debug output ([ee7778d](https://github.com/alandtse/CommonLibVR/commit/ee7778dff172368154835ce00b3b4596d356a11e))
* require use of GetRuntimeData methods ([e8ec7cc](https://github.com/alandtse/CommonLibVR/commit/e8ec7cc136bf59af0e7ef1bb45e5a3c946c8fe4f))
* resolve post-merge compilation issues ([1da4895](https://github.com/alandtse/CommonLibVR/commit/1da4895d5d71668407ad0d1e11bd8f22a8f5259e))
* revert ini library to simpleini ([402de93](https://github.com/alandtse/CommonLibVR/commit/402de9309a3013b7d0973a2a78f4e95f0b02bb28))
* revert key type change ([e1d1b0c](https://github.com/alandtse/CommonLibVR/commit/e1d1b0c7e790489cd529b82c5d2477f91a4435bd))
* Script::CompileAndRun_Impl and BSScaleformTranslator::GetCachedString for AE1130 ([f7dec1c](https://github.com/alandtse/CommonLibVR/commit/f7dec1cbe91473105f42d159f02b697b55b5dd63))
* sort xmake options ([30fe805](https://github.com/alandtse/CommonLibVR/commit/30fe80560f88860cc3591de38aa8bcb90ce947d3))
* support non-ae ([9fe9130](https://github.com/alandtse/CommonLibVR/commit/9fe9130d9e04f7e79740566efb2dbf3df428c113))
* switch to directx toolkit and simplemath ([bb1c575](https://github.com/alandtse/CommonLibVR/commit/bb1c575855c402dc6f064747938bc4f37d8a691f))
* sync Actor::Unk_117 with flat ([162af97](https://github.com/alandtse/CommonLibVR/commit/162af97a709b8d07e94d8966e6d355d044bbbca5))
* TESCameraState vfunc inheritance ([1117d28](https://github.com/alandtse/CommonLibVR/commit/1117d28d96fc744467e73b3b90d1bf267178f326))
* toml save improvements ([8b086e5](https://github.com/alandtse/CommonLibVR/commit/8b086e5e72d058ed079b6424c9fdbb8b384244b3))
* update INPUT_DEVICES ([687930b](https://github.com/alandtse/CommonLibVR/commit/687930b433091305a995744d57a287ae536a1192))
* update offsets for main.h in VR ([9487609](https://github.com/alandtse/CommonLibVR/commit/9487609ee5c03c405519a6944a6aeb6bb0cc8dd0))
* use FLAT size for SE/AE in static_assert ([5d341d4](https://github.com/alandtse/CommonLibVR/commit/5d341d47108de8f1e70de7db9fa8244d34544fd6))
* use REX::W32 instead of simplemath to fix BSShadowLight build issue ([#44](https://github.com/alandtse/CommonLibVR/issues/44)) ([8e42371](https://github.com/alandtse/CommonLibVR/commit/8e42371362b17770a6ad389f48f4a6fdca998e55))
* use runtime version of currentProcess ([3d05419](https://github.com/alandtse/CommonLibVR/commit/3d054198ecb4ef3ff9157a60fd080969f570a8ad))
* user config no longer overrides base config ([9c9e481](https://github.com/alandtse/CommonLibVR/commit/9c9e481472451d022c1218453e127c6c495f2e6e))
* vr specific changes with merge ([b75853e](https://github.com/alandtse/CommonLibVR/commit/b75853e0d0d247b82fb5336f34252401de13e288))
* **VR:** fix BGSShaderParticleGeometryData RE ([f77c621](https://github.com/alandtse/CommonLibVR/commit/f77c621758ce61f6b7ece0237c9517aa07332aab))
* **VR:** keycode inheritance in ButtonEvent ([7994cde](https://github.com/alandtse/CommonLibVR/commit/7994cdea317e8eea452c1fb7f85e79a7fb107daa))
* xmake merge ([#78](https://github.com/alandtse/CommonLibVR/issues/78)) ([8593e41](https://github.com/alandtse/CommonLibVR/commit/8593e41c1f780b5b16b227f4f62e574d01e0ac3d))

### Performance Improvements

* address ai suggestions ([80f72e4](https://github.com/alandtse/CommonLibVR/commit/80f72e442f080aa5a1840124a4abb6105f6343fe))
* make all relocations static ([f62a94d](https://github.com/alandtse/CommonLibVR/commit/f62a94d27a21d7747516a51a9d759424a222deee))
* make more relocations static ([c19a5b4](https://github.com/alandtse/CommonLibVR/commit/c19a5b46efb8d84e651df69cd10a47e981b5ed0a))
* make more relocations static ([bd9cb72](https://github.com/alandtse/CommonLibVR/commit/bd9cb721d5bbfef5a74e10dd677afb8fed584f5c))

### Reverts

* Revert "fix a bug with va_args" ([d478fdf](https://github.com/alandtse/CommonLibVR/commit/d478fdf9ba6145d0058ccf03c3cd73dff5339307))
