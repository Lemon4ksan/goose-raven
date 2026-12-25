# Changelog

## [0.7.0](https://github.com/Lemon4ksan/goose-raven/compare/v0.6.3...v0.7.0) (2026-12-25)


### Features

* **interactivity:** add cursors, touch/gesture queues, frame pacing, and retained scroll offset ([#22](https://github.com/Lemon4ksan/goose-raven/issues/22)) ([8fd6093](https://github.com/Lemon4ksan/goose-raven/commit/8fd60931aac3b237647681d75c67baca9bacd269))

## [0.6.3](https://github.com/Lemon4ksan/goose-raven/compare/v0.6.2...v0.6.3) (2026-12-21)


### Bug Fixes

* **svg:** restore CPU pixel cache for rotated and clipped SVGs ([#20](https://github.com/Lemon4ksan/goose-raven/issues/20)) ([658a17e](https://github.com/Lemon4ksan/goose-raven/commit/658a17e87233ad1ee8bd17fb130401a7e9e79a34))

## [0.6.2](https://github.com/Lemon4ksan/goose-raven/compare/v0.6.1...v0.6.2) (2026-12-21)


### Bug Fixes

* **svg:** use Rtexture_create_from_svg directly instead of Rimage_decode ([#18](https://github.com/Lemon4ksan/goose-raven/issues/18)) ([f915abf](https://github.com/Lemon4ksan/goose-raven/commit/f915abfd16d666687e2c67275f667a840e632e0f))

## [0.6.1](https://github.com/Lemon4ksan/goose-raven/compare/v0.6.0...v0.6.1) (2026-12-16)


### Bug Fixes

* **compositor:** fast-path opacity=1.0 layers and clip offscreen layers to HiDPI viewport ([08897aa](https://github.com/Lemon4ksan/goose-raven/commit/08897aa288f885e0f946b991e43021110f16cfd2))

## [0.6.0](https://github.com/Lemon4ksan/goose-raven/compare/v0.5.1...v0.6.0) (2026-12-15)


### Features

* **compositor:** add conic gradients, geometric clip-path, mix-blend-mode, and alpha-mask layers ([#12](https://github.com/Lemon4ksan/goose-raven/issues/12)) ([6f257f6](https://github.com/Lemon4ksan/goose-raven/commit/6f257f661b50a5d9656bc76662bfce71b0db426d))

## [0.5.1](https://github.com/Lemon4ksan/goose-raven/compare/v0.5.0...v0.5.1) (2026-12-14)


### Bug Fixes

* **compositor:** add analytical 1px AA for gradient hard stops and repeating wrap seams ([#10](https://github.com/Lemon4ksan/goose-raven/issues/10)) ([96ac0e9](https://github.com/Lemon4ksan/goose-raven/commit/96ac0e9c597007f1d9ebe46722dcdb769b15c4ee))

## [0.5.0](https://github.com/Lemon4ksan/goose-raven/compare/v0.4.0...v0.5.0) (2026-12-14)


### Features

* **compositor:** add v0.5.0 Vulkan SPIR-V shaders, drop-shadow filter, 32-stop gradients, blur border clamp, and negative-scale flip ([#8](https://github.com/Lemon4ksan/goose-raven/issues/8)) ([750639b](https://github.com/Lemon4ksan/goose-raven/commit/750639b647caba7bcd3036f63fbdf2d7c0089b7b))

## [0.4.0](https://github.com/Lemon4ksan/goose-raven/compare/v0.3.0...v0.4.0) (2026-12-13)


### Features

* **compositor:** add v0.4.0 elliptical radii, filter chains, backdrop-filter, and element-box shadow cutout ([#6](https://github.com/Lemon4ksan/goose-raven/issues/6)) ([ee7c697](https://github.com/Lemon4ksan/goose-raven/commit/ee7c697167752d772fdec7d2cf961f1396f86093))

## [0.3.0](https://github.com/Lemon4ksan/goose-raven/compare/v0.2.0...v0.3.0) (2026-12-13)


### Features

* **compositor:** add v0.3.0 compositor primitives, SPIR-V UV shader, and window_scale ([#4](https://github.com/Lemon4ksan/goose-raven/issues/4)) ([e514577](https://github.com/Lemon4ksan/goose-raven/commit/e5145774eb0c750daaf5f76749a78e656edccaf8))

## [0.2.0](https://github.com/Lemon4ksan/goose-raven/compare/v0.1.0...v0.2.0) (2026-12-09)


### Features

* add blurred CMD_SHADOW cache and raw DisplayList submission ([#2](https://github.com/Lemon4ksan/goose-raven/issues/2)) ([d053a15](https://github.com/Lemon4ksan/goose-raven/commit/d053a159d87de3be4b8cff8e7305659fead5a65e))

## 0.1.0 (2026-12-02)


### Features

* add Raven v0.3.0 bindgen, decouple browser chrome, and configure CI/release ([d4880c1](https://github.com/Lemon4ksan/goose-raven/commit/d4880c1bf24dee6f63b9d97c6d0093933a5aeeea))
* initialize standalone goose-raven package ([a00c778](https://github.com/Lemon4ksan/goose-raven/commit/a00c7783fbdba35baacfc5b6b313470482b788b2))


### Bug Fixes

* **shim:** bump library generation on Windows RAVEN_LIB_PATH and set +x on tools/*.py ([8a511e7](https://github.com/Lemon4ksan/goose-raven/commit/8a511e7d1350824643a7777aec66c1d8dd9d9869))

## Changelog

All notable changes to `goose-raven` are documented in this file.
Releases are managed automatically by `release-please`.
