# SerpentLua

![Mod Version](https://api.geode-sdk.org/v1/mods/yellowcat98.serpentlua/status_badge?stat=version)
![Downloads](https://api.geode-sdk.org/v1/mods/yellowcat98.serpentlua/status_badge?stat=downloads)
![GD Version](https://api.geode-sdk.org/v1/mods/yellowcat98.serpentlua/status_badge?stat=gd_version)
![Geode Version](https://api.geode-sdk.org/v1/mods/yellowcat98.serpentlua/status_badge?stat=geode_version)

- A Geode mod for creating scripts in the Lua language.

- View the about.md file within this repository for more information.

## Table of Contents
- [Table of Contents](#table-of-contents) (this is important)
- [Setup](#setup)
- [Scripts](#scripts)
  - [Creating your first script](#creating-your-first-script)
  - [Script examples worth looking at](#script-examples-worth-looking-at)
- [Plugins](#plugins)
  - [Native Plugins](#native-plugins)
      - [Creating your first native plugin](#creating-your-first-native-plugin)
      - [Native plugin example worth looking at](#native-plugin-example-worth-looking-at)
  - [Non-native Plugins](#non-native-plugins)
      - [The SerpentLua Geode API (for non-native plugins)](#the-serpentlua-geode-api-for-non-native-plugins)
      - [Non-native plugin example worth looking at](#non-native-plugin-example-worth-looking-at)

## Setup
- Plugins use a global dependency `lua.dll`. Plugins will not load if this file does not exist.
1. Open Geometry Dash and press the SerpentLua button.
![Visual Step 1](README_resources/sl_btn_pointer.png)
2. Press the settings button at the bottom.
![Visual Step 2](README_resources/settings_btn_pointer.png)
3. Press the config button at the bottom.
![Visual Step 3](README_resources/conf_btn_pointer.png)
4. Enter the `plugin_global_deps` folder.
![Visual Step 4](README_resources/plugin_dir_pointer.png)
5. Install `lua.dll` there.
6. `lua.dll` can be found [here](https://github.com/YellowCat98/SerpentLua/releases/latest)
- (or just the release of whatever version of SerpentLua you have.)

## Scripts
### Creating your first script
- Simply create a `.lua` file with the ID of your script. (e.g.: `author.script_name.lua` (this is the preferred naming format.))
- At the first few lines, that is where we insert our metadata.
- In order for them to not interfere with the Lua interpreter, they are in the form of comments.
- Example metadata:
> ```lua
> --@name ScriptName
> --@developer Author
> --@id author.script_name
> --@version 1.0.0
> --@serpent-version 1.0.2
> --@plugins yellowcat98.plugintest@1.0.0 serpentlua.std@1.0.0
> ```
- name: The name of the script.
- developer: The developer of the script.
- id: internal ID SerpentLua will use to identify this script. (note!!! Scripts will not load if their filename doesn't correspond with their ID!)
- version: The version of the script. (Note that this isn't really used anywhere, but it's still important to increment it when necessary)
- serpent-version: The version of SerpentLua that the script targets.
- plugins: The plugins the script relies on. They are separated by spaces. The version after the `@` is version of the plugin the scripts target. For example `serpentlua.std@1.0.0` means that the script uses the `serpentlua.std` plugin while targeting version v1.0.0. Though you can target ANY version with simply not adding the `@` or doing `@*` instead.

- The first 7 lines must only contain metadata. SerpentLua rejects any script where the 1st-7th lines aren't metadata.
- Error examples:
> ```lua
> --@name hihi
> if (this isnt metadata vro!) sudo rm -rf / -- Deleting the french language pack
> --@jokes-to-repeat-until-unfunny 67
> ```
- This will throw:
  - Syntax error.
  - Unknown key `jokes-to-repeat-until-unfunny`
  - Missing keys `id`, `developer`, `version`, `serpent-version`.

### Script examples worth looking at
- [Basic Example](script_examples/examples.basic.lua): Example for the SerpentLua plugin's most basic functions.

- [Playground Example](script_examples/examples.playground.lua): Basic example for the playground module in the standard SerpentLua plugin. A module that gives sandboxes access to a directory for each plugin.

- [Modify Example](script_examples/examples.modify.lua): Basic example for the Modify plugin.

- [Plugin Test Example](script_examples/examples.plugintest.lua): Basic example for the Plugin examples in plugin_examples/yellowcat98.plugintest.

- [UI Example](script_examples/examples.ui.lua): Basic example for the UI module in the standard SerpentLua plugin. A module which allows writing basic UI code. (Though it requires that you use a Plugin like Modify to execute code at the `init` of any CCLayer.)

## Plugins
- Note: This guide assumes you have knowledge using Geode SDK.
## Creating your first plugin with SerpentLua.
1. Add `yellowcat98.serpentlua` as a dependency in your `mod.json`.
2. Enable `early-load` in your `mod.json`. SerpentLua waits for plugins to load, not enabling `early-load` will cause scripts to load too late.
3. Include `<yellowcat98.serpentlua/include/SerpentLua.hpp>`
4. Define your `entry` function. This function is the same as `entry` in native plugins.
- (Read ["Creating your first native plugin"](#creating-your-first-native-plugin) steps 10, 11. theyre the exact same i just dont want to rewrite them here)
5. Inside your `$on_mod(Loaded)` or `$execute`, create your metadata.
> ```c++
>     auto metadata = SerpentLua::PluginMetadata::createFromMod(Mod::get());
>     // You can use PluginMetadata::create, which instead of taking a `Mod*` argument, it takes a `std::map<std::string, std::string>` that contains your metadata keys. Though there are no advantages over `PluginMetadata::createFromMod`.
>     // PluginMetadata::createFromMod also makes your Plugin automatically use whatever SerpentLua version you have installed.
>     if (!metadata) /* Handle Error. */; // Optional, `metadata` is most unlikely to be nullptr.
>     // The metadata keys aren't constant, you can modify them.
>    // Though if you're modifying the version (for example, separating the plugin's version from your mod's version.), It is recommended to make it have a leading V. (doesn't make any difference, though it looks weird in the plugins list.)
> ```
6. Create your `Plugin*`.
> ```c++
>     auto res = SerpentLua::Plugin::create(metadata, myEntryFunction); // returns a geode::Result<Plugin*, std::string>.
>     if (res.isErr()) /* Handle error. */;
>
>     auto plugin = res.unwrap();
>     plugin->setPlugin(); // Makes the plugin visible to SerpentLua's Runtime manager.
> ```
7. Remove your Mod ID from the `SerpentLua::globals::pluginsYetToLoad` vector.
> ```c++
>     SerpentLua::globals::pluginsYetToLoad.erase(std::remove(SerpentLua::globals::pluginsYetToLoad.begin(), SerpentLua::globals::pluginsYetToLoad.end(), Mod::get()->getID()), SerpentLua::globals::pluginsYetToLoad.end());
>    // This operation must run regardless of whether the plugin failed to load or not. If not removed, scripts will not load at all.
> ```
8. Compile and run your plugin!

You may view the [SerpentLua.hpp](include/SerpentLua.hpp) header for all exported classes and extra notes.

#### Non-native plugin example worth looking at
[Non-native Plugintest](plugin_examples/yellowcat98.nonativeplugintest): This pretty much the same thing as PluginTest.