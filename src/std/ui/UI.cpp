#include <std/UI.hpp>
#include <std/PluginEntry.hpp>

using namespace SerpentLua;
using namespace geode::prelude;

CCNode* ScriptBuiltin::ui::Node::getNode(sol::state_view state) {
	return this->node;
}

ScriptBuiltin::Enums::ui::NodeType ScriptBuiltin::ui::Node::getType(sol::this_state state) {
	return this->type;
}

ScriptBuiltin::ui::Node* ScriptBuiltin::ui::Node::create(sol::this_state state, ScriptBuiltin::Enums::ui::NodeType type, sol::table options) {
	auto ret = new ScriptBuiltin::ui::Node();

	switch (type) {
		case ScriptBuiltin::Enums::ui::NodeType::Node: {
			ret->node = CCNode::create(); // options are #NotNeeded
			ScriptBuiltin::ui::AttributeHandler::populateAttributesNode(state, ret);
			break;
		}

		case ScriptBuiltin::Enums::ui::NodeType::Sprite: {
			std::string spriteName = options["sprite"];
			bool frameName = options["frameName"];

			ret->node = frameName ? CCSprite::createWithSpriteFrameName(spriteName.c_str()) : CCSprite::create(spriteName.c_str());
			ScriptBuiltin::ui::AttributeHandler::populateAttributesSprite(state, ret);
			break;
		}

		case ScriptBuiltin::Enums::ui::NodeType::Button: {
			ScriptBuiltin::ui::Node* buttonImageAsNode = options["image"];
			sol::function callback = options["callback"];

			auto buttonImage = static_cast<CCNode*>(buttonImageAsNode->node);

			ret->node = CCMenuItemExt::createSpriteExtra(buttonImage, [callback](CCMenuItemSpriteExtra* sender) {
				return callback(sender);
			});
			ScriptBuiltin::ui::AttributeHandler::populateAttributesButton(state, ret);
			break;
		}

		case ScriptBuiltin::Enums::ui::NodeType::Label: {
			std::string text = options["text"];
			std::string font = options["font"];

			ret->node = CCLabelBMFont::create(text.c_str(), font.c_str());
			ScriptBuiltin::ui::AttributeHandler::populateAttributesLabel(state, ret);
			break;
		}

		case ScriptBuiltin::Enums::ui::NodeType::Menu: {
			ret->node = CCMenu::create();
			ScriptBuiltin::ui::AttributeHandler::populateAttributesMenu(state, ret);
			break;
		}

		case ScriptBuiltin::Enums::ui::NodeType::Alert: {
			const char* title = options.get<const char*>("title");
			std::string content = options["content"];
			const char* btn1 = options.get<const char*>("btn1");
			sol::object btn2Obj = options["btn2"];
			const char* btn2 = (btn2Obj.get_type() == sol::type::string) ? btn2Obj.as<const char*>() : nullptr;
			sol::function callback = options["callback"];

			ret->node = geode::createQuickPopup(title, content, btn1, btn2, [callback](FLAlertLayer* sender, bool btn2) {
				if (callback.get_type() != sol::type::lua_nil) {
					callback(sender, btn2);
				}
			}, false);

			ScriptBuiltin::ui::AttributeHandler::populateAttributesAlert(state, ret);
			break;
		}

		case ScriptBuiltin::Enums::ui::NodeType::Notification: {
			auto content = options.get<std::string>("message");
			sol::object icon = options["icon"];
			sol::object time = options["time"];
			if (icon.is<NotificationIcon>()) {
				ret->node = Notification::create(content, icon.as<NotificationIcon>(), time.is<float>() ? time.as<float>() : NOTIFICATION_DEFAULT_TIME);
			} else if (icon.is<Node*>()) {
				ret->node = Notification::create(content, icon.as<Node*>()->getNode(state), time.is<float>() ? time.as<float>() : NOTIFICATION_DEFAULT_TIME);
			} else {
				ret->node = Notification::create(content, NotificationIcon::None, time.is<float>() ? time.as<float>() : NOTIFICATION_DEFAULT_TIME);
			}

			ScriptBuiltin::ui::AttributeHandler::populateAttributesNotification(state, ret);
			break;
		}
	}

	ret->type = type;

	return ret;
}

ScriptBuiltin::ui::Node* ScriptBuiltin::ui::Node::createFromCCNode(sol::this_state state, sol::object node, ScriptBuiltin::Enums::ui::NodeType type) {
	auto ret = new ScriptBuiltin::ui::Node();

	ret->type = type;

	lua_State* L = state;
	node.push(L);
	CCNode* rawNode = *static_cast<CCNode**>(lua_touserdata(L, -1));
	lua_pop(L, 1);

	ret->node = rawNode;

	ScriptBuiltin::ui::AttributeHandler::populateAttributesAccordingly(state, ret);

	return ret;
}

ScriptBuiltin::ui::Node* ScriptBuiltin::ui::Node::getByID(sol::this_state state, ScriptBuiltin::ui::Node* from, const std::string& id, ScriptBuiltin::Enums::ui::NodeType type) {
	auto ccnode = from->node;

	return ScriptBuiltin::ui::Node::createFromCCNode(state, sol::make_object(state, ccnode->getChildByID(id)), type); // if the id doesnt exist itll just return nullptr lol
}

sol::object ScriptBuiltin::ui::Node::method(sol::this_state ts, const std::string& meth, sol::object value) {
	std::function<sol::object(sol::object)> REALApply = [this, meth](sol::object value) {
		auto attr = this->methods.at(meth);
		return attr.apply(this, value);
	};

	return sol::make_object(ts, REALApply);
}

void ScriptBuiltin::ui::Node::addChild(sol::this_state state, Node* node) {
	if (!this->node) return;
	if (!node || !node->getNode(state)) return;

	this->node->addChild(node->getNode(state));
}

void ScriptBuiltin::ui::Node::addToNode(sol::this_state state, Node* node) {
	if (!this->node) return;
	if (!node || !node->getNode(state)) return;

	node->getNode(state)->addChild(this->node);
}

void bindNodeWrappers(sol::state_view state, sol::table table) {
	table.set_function("createNode", [](sol::this_state ts) {
		sol::state_view view(ts);
		return ScriptBuiltin::ui::Node::create(ts, ScriptBuiltin::Enums::ui::NodeType::Node, view.create_table());
	});

	table.set_function("createSprite", [](sol::this_state ts, const std::string& sprite, bool frameName) {
		sol::state_view view(ts);
		return ScriptBuiltin::ui::Node::create(ts, ScriptBuiltin::Enums::ui::NodeType::Sprite, view.create_table_with(
			"sprite", sprite,
			"frameName", frameName
		));
	});

	table.set_function("createLabel", [](sol::this_state ts, const std::string& text, const std::string& font) {
		sol::state_view view(ts);
		return ScriptBuiltin::ui::Node::create(ts, ScriptBuiltin::Enums::ui::NodeType::Label, view.create_table_with(
			"text", text,
			"font", font
		));
	});

	table.set_function("createButton", [](sol::this_state ts, ScriptBuiltin::ui::Node* node, sol::function callback) {
		sol::state_view view(ts);
		return ScriptBuiltin::ui::Node::create(ts, ScriptBuiltin::Enums::ui::NodeType::Button, view.create_table_with(
			"image", node,
			"callback", callback
		));
	});

	table.set_function("createButtonWithSprite", [](sol::this_state ts, const std::string& sprite, bool frameName, sol::function callback) {
		sol::state_view view(ts);
		return ScriptBuiltin::ui::Node::create(ts, ScriptBuiltin::Enums::ui::NodeType::Button, view.create_table_with(
			"image", ScriptBuiltin::ui::Node::create(ts, ScriptBuiltin::Enums::ui::NodeType::Sprite, view.create_table_with(
				"sprite", sprite,
				"frameName", frameName
			)),
			"callback", callback
		));
	});

	table.set_function("createMenu", [](sol::this_state ts) {
		sol::state_view view(ts);
		return ScriptBuiltin::ui::Node::create(ts, ScriptBuiltin::Enums::ui::NodeType::Menu, view.create_table());
	});

	table.set_function("createAlert",
		[](sol::this_state ts, const char* title, const std::string& content, const char* btn1, sol::object btn2, sol::object function) {
			sol::state_view view(ts);
			return ScriptBuiltin::ui::Node::create(ts, ScriptBuiltin::Enums::ui::NodeType::Alert, view.create_table_with(
				"title", title,
				"content", content,
				"btn1", btn1,
				"btn2", btn2.is<const char*>() ? btn2.as<const char*>() : nullptr,
				"callback", function
			));
		}
	);

	table.set_function("createNotification",
		[](sol::this_state ts, const std::string& message, sol::object icon, sol::object time) {
			sol::state_view view(ts);
			return ScriptBuiltin::ui::Node::create(ts, ScriptBuiltin::Enums::ui::NodeType::Notification, view.create_table_with(
				"message", message,
				"icon", icon,
				"time", time
			));
		}
	);
}

sol::table ScriptBuiltin::ui::entry(sol::state_view state) {
	auto table = state.create_table();

	bindNodeWrappers(state, table);
	table.set_function("getWinSize", [](sol::this_state ts) {
		sol::state_view state = ts;
		return state.create_table_with(
			"width", CCDirector::get()->getWinSize().width,
			"height", CCDirector::get()->getWinSize().height
		);
	});

	table.new_usertype<ScriptBuiltin::ui::Node>("Node", sol::no_constructor,
		"create", &Node::create,
		"getByID", sol::overload(
			[](sol::this_state ts, Node* from, const std::string& id) {
				return ScriptBuiltin::ui::Node::getByID(ts, from, id, ScriptBuiltin::Enums::ui::NodeType::Node);
			},
			[](sol::this_state ts, Node* from, const std::string& id, ScriptBuiltin::Enums::ui::NodeType type) {
				return ScriptBuiltin::ui::Node::getByID(ts, from, id, type);
			}
		),
		"createFromCCNode", sol::overload(
			[](sol::this_state ts, sol::object node, ScriptBuiltin::Enums::ui::NodeType type) {
				return ScriptBuiltin::ui::Node::createFromCCNode(ts, node, type);
			},
			[](sol::this_state ts, sol::object node) {
				return ScriptBuiltin::ui::Node::createFromCCNode(ts, node, ScriptBuiltin::Enums::ui::NodeType::Node);
			}
		),
		"method", &Node::method,
		"addChild", &Node::addChild,
		"addToNode", &Node::addToNode,
		"getType", &Node::getType
	);

	table.set_function("initModify", [&table](sol::this_state ts) {
		ScriptBuiltin::ui::hooks.insert({ts.lua_state(), sol::state_view(ts).create_table()});
	});

	table.set_function("modifyLayer", [&table](sol::this_state ts, std::string id, sol::function function) {
		if (!ScriptBuiltin::ui::hooks.contains(ts.lua_state())) return;
		sol::table hooks = ScriptBuiltin::ui::hooks[ts.lua_state()];

		hooks[id] = function;
	});

	return table;
}