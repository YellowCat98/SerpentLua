--@name SL Example 04
--@id examples.ui
--@version 1.0.0
--@serpent-version 2.0.0
--@developer YellowCat98
--@plugins serpentlua.std@2.0.0


-- Basic example for using the UI system that the SerpentLua plugin provides.
-- You can use this as documentation as it demonstrates pretty much all features of SerpentLua's UI capabilities.

-- This is a very simple counter.

local SL = require("serpentlua.std")

SL.ui.initModify()
-- This function lets SerpentLua know that you're going to modify a layer, SerpentLua will ignore the SL.ui.modifyLayer function below if initModify isn't called.

local counter = 0

-- Node is simply a class that wraps around a data type that lua doesn't understand (CCNode and its derivatives).
--[[
	Types that Node wraps around:
	cocoso2d::CCNode (NodeType.Node)
	cocos2d::CCSprite (NodeType.Sprite)
	cocos2d::CCMenuItemSpriteExtra (NodeType.Button) -- Note that this uses a Geode wrapper around CCMenuItemSpriteExtra which makes it easier to implement this.
	cocos2d::CCLabelBMFont (NodeType.Label)
	cocos2d::CCMenu (NodeType.Menu)
	FLAlertLayer (NodeType.Alert) -- This is a RobTop node.
	geode::Notification (NodeType.Notification) -- Notification is a Geode addition.
]]
-- Any other types that aren't bound are registered of type Node.
-- As long as a type derives from CCNode, it can be registered as Node.
-- NodeType is an enum.
-- An enum is a list of numbers where there are strings that correspond to it. Though usually you'll always refer to it by its name.
-- Usage: SL.Enums.ui.NodeType.X

-- The Node IDs mod assigns a string ID to every vanilla node, this includes the second child of the scene tree. In the case of the main menu, it's "MenuLayer".
-- Because of this, it allows us to identify which layer we're modifying.
-- SerpentLua makes use of this to allow modifying every layer separately.
-- To find these IDs, it is advised to install the DevTools mod to observe the node tree.
-- This also allows you to modify other mods' layers, but it's important to keep in mind that mods change with updates.
SL.ui.modifyLayer("MenuLayer", function(self)
	-- Because Node IDs provides a simple way to retrieve a specific node through a string ID, we can use the getByID function to construct a Node
	local bottomMenu = self:getByID("bottom-menu", SL.enums.ui.NodeType.Menu)
	local rightSideMenu = self:getByID("right-side-menu", SL.enums.ui.NodeType.Menu)
	-- getByID returns nil if the ID doesn't exist. If you're not sure that a node of that ID exists, make sure to check if it is and handle accordingly.
	-- In this case, these will always exist and you can assume they exist.

	local label = SL.ui.createLabel(string.format("Counter: %d", counter), "bigFont.fnt")
	-- SL.ui.createLabel is just a wrapper around the SL.ui.Node.create(SL.enums.ui.NodeType.Label, {text="...",font="..."})
	-- The same goes for other types.
	label:method("setID")("counter-id")
	-- `method` is a function that returns another function that simply calls the method you want to call.
	-- Usage: node:method("<method-name>")(args...)
	label:method("setPosition")({
		x=SL.ui.getWinSize().width/2,
		y=SL.ui.getWinSize().height/2
	})
	-- getWinSize is self explanatory. Returns a table {width, height} containing the width and height of the game's window.

	local node = SL.ui.createButtonWithSprite("GJ_button_01.png", false, function(sender)
		counter = counter+1
		label:method("setString")(string.format("Counter: %d", counter))

		local notif = SL.ui.createNotification("Incremented counter by ONE", SL.enums.ui.NotificationIcon.Info, 6.1)
		notif:method("show")()
		-- A notification node simply shows a notification for a specified duration of time with an icon.
		-- There are 6 presets, all in the NotificationIcon enum. None, Loading, Success, Info, Warning, Error
		-- Setting the time to 0 causes it to show infinitely unless the "hide" method is called.
	end)
	-- You may also use SL.ui.createButton to create a button with another Node as its image.
	-- SL.ui.createButtonWithSprite does the same thing as SL.ui.createButton(SL.ui.createSprite(sprite, framename), function).
	-- The first argument is the sprite's name.
	-- The second boolean argument is whether the sprite comes from a sprite sheet or not.
	-- The last argument is the function that gets called when the button is pressed.
	node:method("setID")("my-counter")

	bottomMenu:addChild(node)

	self:addChild(label)

	-- Below is an example of using the Alert node type.
	local alertButton = SL.ui.createButtonWithSprite("GJ_button_03.png", false, function(sender) -- forgot to mention this, `sender` is just the button itself, though you have to use createFromCCNode to use it within the callback.
		local alert = SL.ui.createAlert("SerpentLua", "Hello from my custom script!", "OK") -- (yes this is a reference to Geode SDK mod example)
		-- First argument is the title, the second is the content of the alert, and the third is the text within the button.
		alert:method("show")() -- Alert's only exclusive method is `show`.
	end)
	bottomMenu:addChild(alertButton) -- note that buttons are only clickable if their parent is a `Menu` node.

	-- Below is an even better example of using the Alert node type the awesome way.
	local awesomeAlertButton = SL.ui.createButtonWithSprite("GJ_button_02.png", false, function(sender)
		local alert = SL.ui.createAlert(
			"SerpentLua: Conditional",
			"You're <cb>blue</c> now!\nThis is my special attack.\nHit one of the buttons to print something to your terminal.", -- the Alert node type supports the color codes that RobTop uses.
			"Print Hello", "Print Script Name", --"Print Hello" is the first button, "Print Script Name" is the second button.
			function(sender, btn2)
				-- The first argument is the `alert` type itself, though you have to use createFromCCNode to access its members.
				-- The second argument is a boolean. In this case, `btn2` is false if Print Hello is pressed, otherwise true if `Print Script Name` is pressed.
				if btn2 then
					local metadata = SL.ScriptMetadata.get()
					SL.log.info(string.format("Script Name: %s", metadata.name))
				else
					SL.log.info("Hello")
				end
			end
		)
		alert:method("show")()
	end)
	rightSideMenu:addChild(awesomeAlertButton)


	rightSideMenu:method("updateLayout")()
	bottomMenu:method("updateLayout")()
	-- This function automatically positions and shifts the other buttons to accomodate yours.
	-- This is the only exclusive method in Menu. Only call this method after you've already added all your nodes.
end)

--[[
	Creating a Node through the manual way: (the two big lines `||` indicate "or")
	SL.ui.createNode <=> SL.ui.Node.create(SL.enums.ui.NodeType.Node, {})
	SL.ui.createSprite <=> SL.ui.Node.create(SL.enums.ui.NodeType.Sprite, {sprite=string, frameName=bool})
	SL.ui.createButton <=> SL.ui.Node.create(SL.enums.ui.NodeType.Button, {image=Node, callback=function})
	SL.ui.createLabel <=> SL.ui.Node.create(SL.enums.ui.NodeType.Label, {text=string, font=string})
	SL.ui.createMenu <=> SL.ui.Node.create(SL.enums.ui.NodeType.Menu, {})
	SL.ui.createAlert <=> SL.ui.Node.create(SL.enums.ui.NodeType.Alert, {title=string, content=string, btn1=string, btn2=string, callback=function})
	SL.ui.createNotification <=> SL.ui.Node.create(SL.enums.ui.NodeType.Notification, {message=string, icon=NotificationIcon||Node||none, time=number||none})
]]
-- I personally don't see any use case for these functions, but they're here if you want to use them.