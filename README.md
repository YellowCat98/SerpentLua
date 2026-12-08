# SerpentLua

![Mod Version](https://api.geode-sdk.org/v1/mods/yellowcat98.serpentlua/status_badge?stat=version)
![Downloads](https://api.geode-sdk.org/v1/mods/yellowcat98.serpentlua/status_badge?stat=downloads)
![GD Version](https://api.geode-sdk.org/v1/mods/yellowcat98.serpentlua/status_badge?stat=gd_version)
![Geode Version](https://api.geode-sdk.org/v1/mods/yellowcat98.serpentlua/status_badge?stat=geode_version)

- A Geode mod for creating scripts in the Lua language.

- This assumes you've read the about.md of this repository.

## Table of Contents
- [Table of Contents](#table-of-contents) (this is important)
- [Setup](#setup)
- [Scripts](#scripts)
  - [Creating your first script](#creating-your-first-script)
  - [Script examples worth looking at](#script-examples-worth-looking-at)
- [Plugins](#plugins)
  - [Creating your first plugin](#creating-your-first-plugin)
    - [Defintions](#definitions)
    - [Steps](#steps)
  - [Examples worth looking at](#examples-worth-looking-at)

## Scripts
### Creating your first script
1. Simply create a `.lua` file with the ID of your script. (e.g.: `author.script_name.lua` (this is the preferred convention for the name of the file and the script's ID))
At the first few lines, that is where we insert our metadata.

In order for them to not interfere with the Lua interpreter, they are in the form of comments, for example:
> ```lua
> --@name ScriptName
> --@developer Author
> --@id author.script_name
> --@version 1.0.0
> --@serpent-version 2.0.0
> --@plugins yellowcat98.plugintest@2.0.0 serpentlua.std@2.0.0
> ```

name: The name of the script.

developer: The developer of the script.

id: internal ID SerpentLua will use to identify this script. (note!!! Scripts will not load if their filename doesn't correspond with their ID!)

version: The version of the script. (This doesn't really do anything and only exists for funsies)

serpent-version: The version of SerpentLua that the script targets.

plugins: The plugins the script relies on. They are separated by spaces. The version after the `@` is version of the plugin the scripts target. For example `serpentlua.std@1.0.0` means that the script uses the `serpentlua.std` plugin while targeting version v1.0.0. Though you can target ANY version with simply not adding the `@` or doing `@*` instead.

The first 7 lines must only contain metadata. SerpentLua rejects any script where the 1st-7th lines aren't metadata. Here are examples of an error:
> ```lua
> --@name hihi
> if (this isnt metadata vro!) sudo rm -rf / -- Deleting the french language pack
> --@jokes-to-repeat-until-unfunny 67
> ```

This will throw:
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
- Note: This guide assumes you have knowledge using Geode SDK for writing mods. If you're just looking to write scripts, you don't need this unless you're interested in writing plugins.
## Creating your first plugin.

### Definitions
- Entry function: A function of signature `void(lua_State*)` that gets called whenever a script initializes.

### Steps

1. Add `yellowcat98.serpentlua` as a dependency in your `mod.json`. You don't need to make it required. You don't need any extra setup as SerpentLua has an automatically included CMake file that adds all the necessary tools needed, ensuring the compiler won't get an orgasm trying to build and ensuring your sanity.
2. Enable `early-load` in your `mod.json`. SerpentLua waits for plugins to load, not enabling `early-load` will cause scripts to load too late.
3. Include `<yellowcat98.serpentlua/api/SerpentLua.hpp>`. You can read that header file as it contains some useful functions with comment documentation.
4. (Optional!) add `namespace SL = SerpentLua::api;` for convenience. This guide will assume you've done it. But if you didn't, replace any occurence of `SL` with `SerpentLua::api` and you'll be fine!
5. In `$on_mod(Loaded)`, call `SL::Plugin::create`:
> ```c++
> SL::Plugin::create({
>     {"name", "insert name"},
>     {"id", "insert id (plugins have separate ids)"},
>     {"version", "insert version"}
> }, Mod::get(), /* insert entry function here. */)
> ```
Plugins have a separate name, version, and ID from the mod that is creatin them. Though you can still just use your mod's metadata if you wish. Creating multiple plugins is allowed by SerpentLua.
6. Call `SL::Plugin::initDone`:
> ```c++
> SL::Plugin::initDone(Mod::get());
> ```
This function declares to SerpentLua that your mod has loaded all of its plugins and that it should start loading scripts. This is why it's important to have your mod load early with `early-load`.
7. You're all set!

## Plugin developing advice
Always make sure all of your plugin's functions, members, or anything else is in a Lua table. This table should be the plugin's ID and most scripts will expect that.

Avoid modifying other plugins or the entire Lua state.

Take into account that there is more than a single script, if a plugin needs to store flags related to scripts, make sure to keep them separate. the SerpentLua standard plugin does this.

Despite the fact that the SerpentLua API allows this, please don't call `SL::Plugin::create` with other `Mod*` instances other than your own unless you have a really good reason to.

## Examples worth looking at
[PluginTest](plugin_examples/yellowcat98.plugintest): This is a simple test mod for a plugin.