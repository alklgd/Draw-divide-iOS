# Draw Divide (iOS)

iOS port of [Draw Divide](https://github.com/matcool/geode-mods/tree/main/draw-divide) by zmx and mat (Geode mod, id `user.draw-divide-ios`).
Renders at the screen's refresh rate (`UIScreen.maximumFramesPerSecond`, 60 fallback) while game logic keeps running at your FPS setting.

## Build a .geode file (no Mac needed)

1. Create a new GitHub repository and push this folder's contents to it (the repo root must contain `mod.json`, `CMakeLists.txt`, `src/`, `.github/`).
2. Open the repo's **Actions** tab. The "Build iOS Geode Mod" workflow runs on every push (or start it with **Run workflow**). It uses a macOS runner and [geode-sdk/build-geode-mod](https://github.com/geode-sdk/build-geode-mod) with `target: iOS`.
3. When it's green, open the run and download the **draw-divide-ios** artifact (a zip containing `user.draw-divide-ios.geode`). Unzip it.
4. Transfer the `.geode` file to your iPhone/iPad (Files, AirDrop...) and install it into Geode on iOS by following your iOS launcher's instructions for adding mods (see https://github.com/geode-sdk/ios-launcher).

## Notes

- Requires Geode 6.1.0 or newer on iOS (Geode 6.1.0 targets GD 2.2091). Lower `"geode"` in mod.json if you run an older Geode, but the build uses the SDK version given there.
- Not compiled/tested on-device by the author of this port; check the Actions log for build errors.
- Original code: see LICENSE-ORIGINAL.
