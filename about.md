# Draw Divide (iOS)

An iOS port of **Draw Divide**, originally made by **zmx** and **mat** for Windows
([original source](https://github.com/matcool/geode-mods/tree/main/draw-divide)).

This mod makes the game only render at your screen's native refresh rate (60 Hz, or 120 Hz on ProMotion iPhones/iPads), while still running all the game logic at whatever FPS you set the game to.

Meaning you get the benefit of a higher FPS setting (lower input delay) while not rendering every one of those frames.

The only change from the original is how the refresh rate is detected: the Windows display API was replaced with `UIScreen.maximumFramesPerSecond`. You can still override the visual FPS in the settings.

Note: The vanilla FPS counter will display the "TPS" and not the visual FPS count.

Note: On iOS the game's frame loop is driven by the display, so this mod only has an effect when the game is set to run logic faster than the screen refresh rate.

## Credits

All credit for the idea and original implementation goes to zmx and mat.
