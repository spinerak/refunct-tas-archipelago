enum ArchipelagoDisplayStyle {
    Off,
    Classic,
    ColorCoded
}

struct ColorfulText {
    text: string,
    color: Color
}

enum Anchor {
    TopLeft,    TopCenter,    TopRight,
    CenterLeft, Center,       CenterRight,
    BottomLeft, BottomCenter, BottomRight,
    BottomishCenter
}

static AP_COLOR_REFUNCT = Color { red: 0.996, green: 0.000, blue: 0.443, alpha: 1. };
static AP_COLOR_RED     = Color { red: 0.600, green: 0.160, blue: 0.227, alpha: 1. };
static AP_COLOR_CYAN    = Color { red: 0.000, green: 0.627, blue: 0.698, alpha: 1. };
static AP_COLOR_GREEN   = Color { red: 0.231, green: 0.600, blue: 0.165, alpha: 1. };
static AP_COLOR_YELLOW  = Color { red: 0.600, green: 0.533, blue: 0.165, alpha: 1. };
static AP_COLOR_MAGENTA = Color { red: 1.000, green: 0.000, blue: 1.000, alpha: 1. };
static AP_COLOR_GRAY_BG = Color { red: 0., green: 0., blue: 0., alpha: 0.6 };
static AP_COLOR_CLEAR   = Color { red: 0., green: 0., blue: 0., alpha: 0.0 };

fn create_archipelago_menu() -> Ui {
    let elements = List::new();

    if GAMEMODE_STATE.started {
        return create_minigames_menu();
    }

    if !ARCHIPELAGO_STATE.ap_connected {
        elements.push(UiElement::Button(UiButton {
            label: Text { text: "Archipelago Connect" },
            onclick: fn(label: Text) {
                add_component(AP_LOG_COMPONENT);
                enter_ui(create_archipelago_connection_details_menu());
            },
        }));
    }

    if ARCHIPELAGO_STATE.ap_connected {
        elements.push(UiElement::Button(UiButton {
            label: Text { text: "Change gamemode" },
            onclick: fn(label: Text) {
                enter_ui(create_archipelago_gamemodes_menu());
            },
        }));
    }

    if ARCHIPELAGO_STATE.ap_connected {
        elements.push(UiElement::Button(UiButton {
            label: Text { text: "Connection Details" },
            onclick: fn(label: Text) {
                enter_ui(create_archipelago_connection_details_menu());
            },
        }));
    }

    elements.push(UiElement::Button(UiButton {
        label: Text { text: "Archipelago Settings" },
        onclick: fn(label: Text) {
            enter_ui(create_archipelago_settings_menu());
        },
    }));

    if !ARCHIPELAGO_STATE.ap_connected {
        elements.push(UiElement::Button(UiButton {
            label: Text { text: "Map Editor" },
            onclick: fn(label: Text) {
                enter_ui(create_map_editor_menu());
            },
        }));
        elements.push(UiElement::Button(UiButton {
            label: Text { text: "Practice Menu" },
            onclick: fn(label: Text) {
                enter_ui(create_practice_menu());
            },
        }));
        elements.push(UiElement::Button(UiButton {
            label: Text { text: "Offline Minigames" },
            onclick: fn(label: Text) {
                enter_ui(create_minigames_menu());
            },
        }));
    }

    elements.push(UiElement::Button(UiButton {
        label: Text { text: "Back" },
        onclick: fn(label: Text) { leave_ui(); },
    }));
    

    if ARCHIPELAGO_STATE.ap_connected {
        Ui::new("Archipelago Menu", elements)
    } else {
        Ui::new("Mod Menu", elements)
    }
}

struct ArchipelagoConnectionDetails {
    server: string,
    port: string,
    slot: string,
    password: string,
}

static mut ARCHIPELAGO_CONNECTION_DETAILS = ArchipelagoConnectionDetails {
    server: SETTINGS.archipelago_last_server,
    port: SETTINGS.archipelago_last_port,
    slot: SETTINGS.archipelago_last_slot,
    password: "",
};

fn create_archipelago_connection_details_menu() -> Ui {
    let elements = List::new();

    elements.push(UiElement::Input(Input {
        label: Text { text: "Server" },
        input: f"{ARCHIPELAGO_CONNECTION_DETAILS.server}",
        onclick: fn(input: string) {},
        onchange: fn(input: string) { ARCHIPELAGO_CONNECTION_DETAILS.server = input.trim(); },
    }));
    elements.push(UiElement::Input(Input {
        label: Text { text: "Port" },
        input: f"{ARCHIPELAGO_CONNECTION_DETAILS.port}",
        onclick: fn(input: string) {},
        onchange: fn(input: string) { ARCHIPELAGO_CONNECTION_DETAILS.port = input.trim(); },
    }));
    elements.push(UiElement::Input(Input {
        label: Text { text: "Slot" },
        input: f"{ARCHIPELAGO_CONNECTION_DETAILS.slot}",
        onclick: fn(input: string) {},
        onchange: fn(input: string) { ARCHIPELAGO_CONNECTION_DETAILS.slot = input.trim(); },
    }));
    elements.push(UiElement::Input(Input {
        label: Text { text: "Password" },
        input: f"{ARCHIPELAGO_CONNECTION_DETAILS.password}",
        onclick: fn(input: string) {},
        onchange: fn(input: string) { ARCHIPELAGO_CONNECTION_DETAILS.password = input; },
    }));

    if ARCHIPELAGO_STATE.ap_connected {
        elements.push(UiElement::FloatInput(FloatInput {
            label: Text { text: "See number of players" },
            input: f"{Tas::is_bounce_on()}",
            onclick: fn(input: string) {},
            onchange: fn(input: string) {
                match input.parse_int() {
                    Result::Ok(val) => {
                        Tas::set_bounce(val);
                    },
                    Result::Err(e) => (),
                }
            },
        }));
        elements.push(UiElement::Chooser(Chooser {
            label: Text { text: "Death Link" },
            options: List::of(Text { text: "On" }, Text { text: "Off" }),
            selected: if Tas::is_death_link_on() { 0 } else { 1 },
            onchange: fn(index: int) {
                if index == 0 {
                    Tas::set_death_link(true);
                } else {
                    Tas::set_death_link(false);
                }
            },
        }));
        elements.push(UiElement::Button(UiButton {
            label: Text { text: "Disconnect" },
            onclick: fn(label: Text) {
                Tas::archipelago_disconnect();
                remove_component(ARCHIPELAGO_COMPONENT);
                add_component(ARCHIPELAGO_DISCONNECTED_INFO_COMPONENT);
                ARCHIPELAGO_STATE.ap_connected = false;
                leave_ui(); leave_ui();
            },
        }));
    } else {
        elements.push(UiElement::Button(UiButton {
            label: Text { text: "Connect" },
            onclick: fn(label: Text) {
                ARCHIPELAGO_STATE = fresh_archipelago_state();
                let password = ARCHIPELAGO_CONNECTION_DETAILS.password;
                ARCHIPELAGO_CONNECTION_DETAILS.password = "";
                Tas::archipelago_connect(
                    f"{ARCHIPELAGO_CONNECTION_DETAILS.server}:{ARCHIPELAGO_CONNECTION_DETAILS.port}",
                    "Refunct",
                    ARCHIPELAGO_CONNECTION_DETAILS.slot,
                    if password == "" { Option::None } else { Option::Some(password) }
                );
                SETTINGS.archipelago_last_server = ARCHIPELAGO_CONNECTION_DETAILS.server;
                SETTINGS.archipelago_last_port = ARCHIPELAGO_CONNECTION_DETAILS.port;
                SETTINGS.archipelago_last_slot = ARCHIPELAGO_CONNECTION_DETAILS.slot;
                SETTINGS.store();
                remove_component(ARCHIPELAGO_DISCONNECTED_INFO_COMPONENT);
                add_component(ARCHIPELAGO_COMPONENT);
                leave_ui(); leave_ui(); // Now we're two levels deep
            },
        }));
    }

    elements.push(UiElement::Button(UiButton {
        label: Text { text: "Back" },
        onclick: fn(label: Text) { leave_ui(); },
    }));

    Ui::new("Connection Details", elements)
}

fn create_archipelago_settings_menu() -> Ui {
    Ui::new("Settings", List::of(
        UiElement::FloatInput(FloatInput {
            label: Text { text: "UI Scale (0.2 - 1.0)" },
            input: f"{SETTINGS.ui_scale}",
            onclick: fn(input: string) {},
            onchange: fn(input: string) {
                match input.parse_float() {
                    Result::Ok(size) => if 0.2 <= size && size <= 1.0 {
                        SETTINGS.ui_scale = size;
                        SETTINGS.store();
                    },
                    Result::Err(e) => {},
                }
            },
        }),
        UiElement::Chooser(Chooser {
            label: Text { text: "AP Display Style" },
            options: List::of(
                Text { text: "Off" },
                Text { text: "Classic (shown on main menu)" },
                Text { text: "Color Coded" }
            ),
            selected: match SETTINGS.archipelago_display_style {
                ArchipelagoDisplayStyle::Off => 0,
                ArchipelagoDisplayStyle::Classic => 1,
                ArchipelagoDisplayStyle::ColorCoded => 2
            },
            onchange: fn(index: int) {
                match index {
                    0 => { SETTINGS.archipelago_display_style = ArchipelagoDisplayStyle::Off },
                    1 => { SETTINGS.archipelago_display_style = ArchipelagoDisplayStyle::Classic },
                    2 => { SETTINGS.archipelago_display_style = ArchipelagoDisplayStyle::ColorCoded },
                    _ => panic(f"unknown display_style index {index}"),
                }
                SETTINGS.store();
            }
        }),
        UiElement::Chooser(Chooser {
            label: Text { text: "AP Display Position" },
            options: List::of(
                Text { text: "Top Left" },
                Text { text: "Top Center" },
                Text { text: "Top Right" },
                Text { text: "Center Right" },
                Text { text: "Bottom Right" },
                Text { text: "Bottom Center" },
                Text { text: "Bottom Left" },
                Text { text: "Center Left" }
            ),
            selected: match SETTINGS.archipelago_display_position {
                Anchor::TopLeft => 0,
                Anchor::TopCenter => 1,
                Anchor::TopRight => 2,
                Anchor::CenterRight => 3,
                Anchor::BottomRight => 4,
                Anchor::BottomCenter => 5,
                Anchor::BottomLeft => 6,
                Anchor::CenterLeft => 7,
                pos => panic(f"unknown archipelago display position: {pos}")
            },
            onchange: fn(index: int) {
                match index {
                    0 => { SETTINGS.archipelago_display_position = Anchor::TopLeft; },
                    1 => { SETTINGS.archipelago_display_position = Anchor::TopCenter; },
                    2 => { SETTINGS.archipelago_display_position = Anchor::TopRight; },
                    3 => { SETTINGS.archipelago_display_position = Anchor::CenterRight; },
                    4 => { SETTINGS.archipelago_display_position = Anchor::BottomRight; },
                    5 => { SETTINGS.archipelago_display_position = Anchor::BottomCenter; },
                    6 => { SETTINGS.archipelago_display_position = Anchor::BottomLeft; },
                    7 => { SETTINGS.archipelago_display_position = Anchor::CenterLeft; },
                    _ => panic(f"unknown archipelago display index: {index}"),
                }
                SETTINGS.store();
            },
        }),
        UiElement::Chooser(Chooser {
            label: Text { text: "Platform Display" },
            options: List::of(Text { text: "On" }, Text { text: "Off" }),
            selected: if SETTINGS.platform_display_enabled { 0 } else { 1 },
            onchange: fn(index: int) {
                if index == 0 {
                    SETTINGS.platform_display_enabled = true;
                } else {
                    SETTINGS.platform_display_enabled = false;
                }
                SETTINGS.store();
            },
        }),
        UiElement::Chooser(Chooser {
            label: Text { text: "Platform Display Position" },
            options: List::of(
                Text { text: "Top Left" },
                Text { text: "Top Center" },
                Text { text: "Top Right" },
                Text { text: "Center Right" },
                Text { text: "Bottom Right" },
                Text { text: "Bottom Center" },
                Text { text: "Bottom Left" },
                Text { text: "Center Left" }
            ),
            selected: match SETTINGS.platform_display_position {
                Anchor::TopLeft => 0,
                Anchor::TopCenter => 1,
                Anchor::TopRight => 2,
                Anchor::CenterRight => 3,
                Anchor::BottomRight => 4,
                Anchor::BottomCenter => 5,
                Anchor::BottomLeft => 6,
                Anchor::CenterLeft => 7,
                pos => panic(f"unknown archipelago display position: {pos}")
            },
            onchange: fn(index: int) {
                match index {
                    0 => { SETTINGS.platform_display_position = Anchor::TopLeft; },
                    1 => { SETTINGS.platform_display_position = Anchor::TopCenter; },
                    2 => { SETTINGS.platform_display_position = Anchor::TopRight; },
                    3 => { SETTINGS.platform_display_position = Anchor::CenterRight; },
                    4 => { SETTINGS.platform_display_position = Anchor::BottomRight; },
                    5 => { SETTINGS.platform_display_position = Anchor::BottomCenter; },
                    6 => { SETTINGS.platform_display_position = Anchor::BottomLeft; },
                    7 => { SETTINGS.platform_display_position = Anchor::CenterLeft; },
                    _ => panic(f"unknown archipelago display index: {index}"),
                }
                SETTINGS.store();
            },
        }),
        UiElement::Chooser(Chooser {
            label: Text { text: "Other Player Names" },
            options: List::of(Text { text: "On" }, Text { text: "Off" }),
            selected: if SETTINGS.player_names_enabled { 0 } else { 1 },
            onchange: fn(index: int) {
                SETTINGS.player_names_enabled = index == 0;
                SETTINGS.store();
            },
        }),
        UiElement::Chooser(Chooser {
            label: Text { text: "Other Player Collision" },
            options: List::of(Text { text: "On" }, Text { text: "Off" }),
            selected: if SETTINGS.other_player_collision_enabled { 0 } else { 1 },
            onchange: fn(index: int) {
                SETTINGS.other_player_collision_enabled = index == 0;
                SETTINGS.store();
                for key in ARCHIPELAGO_STATE.multiplayer_info.keys() {
                    update_other_player_collision(key);
                }
            },
        }),
        UiElement::Button(UiButton { label: Text { text: "--" }, onclick: fn(label: Text) {} }),
        UiElement::Chooser(Chooser {
            label: Text { text: "Minimap" },
            options: List::of(Text { text: "On" }, Text { text: "Off" }),
            selected: if SETTINGS.minimap_enabled { 0 } else { 1 },
            onchange: fn(index: int) {
                if index == 0 {
                    add_component(MINIMAP_COMPONENT);
                    SETTINGS.minimap_enabled = true;
                    SETTINGS.store();
                } else {
                    remove_component(MINIMAP_COMPONENT);
                    SETTINGS.minimap_enabled = false;
                    SETTINGS.store();
                }
            },
        }),
        UiElement::FloatInput(FloatInput {
            label: Text { text: "Minimap Size (0.2 - 1.0) " },
            input: f"{MINIMAP_STATE.size}",
            onclick: fn(input: string) {},
            onchange: fn(input: string) {
                match input.parse_float() {
                    Result::Ok(size) => if 0.2 <= size && size <= 1.0 {
                        MINIMAP_STATE.calculate_minimap_size(size);
                        SETTINGS.minimap_size = size;
                        SETTINGS.store();
                    },
                    Result::Err(e) => {},
                }
            },
        }),
        UiElement::FloatInput(FloatInput {
            label: Text { text: "Minimap Alpha (0.2 - 1.0)" },
            input: f"{MINIMAP_STATE.alpha}",
            onclick: fn(input: string) {},
            onchange: fn(input: string) {
                match input.parse_float() {
                    Result::Ok(alpha) => if 0.2 <= alpha && alpha <= 1.0 {
                        MINIMAP_STATE.alpha = alpha;
                        Tas::set_minimap_alpha(alpha);
                        SETTINGS.minimap_alpha = alpha;
                        SETTINGS.store();
                    },
                    Result::Err(e) => {},
                }
            },
        }),
        UiElement::Chooser(Chooser {
            label: Text { text: "Minimap Position" },
            options: List::of(
                Text { text: "Top Left" },
                Text { text: "Top Center" },
                Text { text: "Top Right" },
                Text { text: "Center Right" },
                Text { text: "Bottom Right" },
                Text { text: "Bottom Center" },
                Text { text: "Bottom Left" },
                Text { text: "Center Left" },
                Text { text: "Center" },
            ),
            selected: match SETTINGS.minimap_position {
                MinimapPosition::TopLeft => 0,
                MinimapPosition::TopCenter => 1,
                MinimapPosition::TopRight => 2,
                MinimapPosition::CenterRight => 3,
                MinimapPosition::BottomRight => 4,
                MinimapPosition::BottomCenter => 5,
                MinimapPosition::BottomLeft => 6,
                MinimapPosition::CenterLeft => 7,
                MinimapPosition::Center => 8,
            },
            onchange: fn(index: int) {
                match index {
                    0 => { SETTINGS.minimap_position = MinimapPosition::TopLeft; },
                    1 => { SETTINGS.minimap_position = MinimapPosition::TopCenter; },
                    2 => { SETTINGS.minimap_position = MinimapPosition::TopRight; },
                    3 => { SETTINGS.minimap_position = MinimapPosition::CenterRight; },
                    4 => { SETTINGS.minimap_position = MinimapPosition::BottomRight; },
                    5 => { SETTINGS.minimap_position = MinimapPosition::BottomCenter; },
                    6 => { SETTINGS.minimap_position = MinimapPosition::BottomLeft; },
                    7 => { SETTINGS.minimap_position = MinimapPosition::CenterLeft; },
                    8 => { SETTINGS.minimap_position = MinimapPosition::Center; },
                    _ => panic(f"unknown index {index}"),
                }
                SETTINGS.store();
                MINIMAP_STATE.calculate_minimap_size(MINIMAP_STATE.size);
            },
        }),
        UiElement::Button(UiButton { label: Text { text: "--" }, onclick: fn(label: Text) {} }),
        UiElement::Chooser(Chooser {
            label: Text { text: "Show Logs" },
            options: List::of(
                Text { text: "Temporarily" },
                Text { text: "Forever" },
                Text { text: "Never" },
            ),
            selected: match SETTINGS.archipelago_log_display {
                ArchipelagoLogDisplay::Temporary => 0,
                ArchipelagoLogDisplay::On => 1,
                ArchipelagoLogDisplay::Off => 2,
            },
            onchange: fn(index: int) {
                match index {
                    0 => { SETTINGS.archipelago_log_display = ArchipelagoLogDisplay::Temporary; },
                    1 => { SETTINGS.archipelago_log_display = ArchipelagoLogDisplay::On; },
                    2 => { SETTINGS.archipelago_log_display = ArchipelagoLogDisplay::Off; },
                    _ => panic(f"unknown index {index}"),
                };
                SETTINGS.store();
            },
        }),
        UiElement::Chooser(Chooser {
            label: Text { text: "Items you send/receive" },
            options: List::of(
                Text { text: "Show All" },
                Text { text: "Show Only Progressive" },
                Text { text: "Show None" },
            ),
            selected: match SETTINGS.archipelago_log_level_player_items {
                ArchipelagoLogLevel::AllMessages => 0,
                ArchipelagoLogLevel::OnlyProgressive => 1,
                ArchipelagoLogLevel::NoMessages => 2,
            },
            onchange: fn(index: int) {
                match index {
                    0 => { SETTINGS.archipelago_log_level_player_items = ArchipelagoLogLevel::AllMessages; },
                    1 => { SETTINGS.archipelago_log_level_player_items = ArchipelagoLogLevel::OnlyProgressive; },
                    2 => { SETTINGS.archipelago_log_level_player_items = ArchipelagoLogLevel::NoMessages; },
                    _ => panic(f"unknown index {index}"),
                };
                SETTINGS.store();
            },
        }),
        UiElement::Chooser(Chooser {
            label: Text { text: "Items others send/receive" },
            options: List::of(
                Text { text: "Show All" },
                Text { text: "Show Only Progressive" },
                Text { text: "Show None" },
            ),
            selected: match SETTINGS.archipelago_log_level_other_items {
                ArchipelagoLogLevel::AllMessages => 0,
                ArchipelagoLogLevel::OnlyProgressive => 1,
                ArchipelagoLogLevel::NoMessages => 2,
            },
            onchange: fn(index: int) {
                match index {
                    0 => { SETTINGS.archipelago_log_level_other_items = ArchipelagoLogLevel::AllMessages; },
                    1 => { SETTINGS.archipelago_log_level_other_items = ArchipelagoLogLevel::OnlyProgressive; },
                    2 => { SETTINGS.archipelago_log_level_other_items = ArchipelagoLogLevel::NoMessages; },
                    _ => panic(f"unknown index {index}"),
                };
                SETTINGS.store();
            },
        }),
        UiElement::Chooser(Chooser {
            label: Text { text: "Other AP messages" },
            options: List::of(
                Text { text: "Show All" },
                Text { text: "Show None" },
            ),
            selected: match SETTINGS.archipelago_log_level_other_messages {
                ArchipelagoLogLevel::AllMessages => 0,
                ArchipelagoLogLevel::NoMessages => 1,
                ArchipelagoLogLevel::OnlyProgressive => 999,  // na
            },
            onchange: fn(index: int) {
                match index {
                    0 => { SETTINGS.archipelago_log_level_other_messages = ArchipelagoLogLevel::AllMessages; },
                    1 => { SETTINGS.archipelago_log_level_other_messages = ArchipelagoLogLevel::NoMessages; },
                    _ => panic(f"unknown index {index}"),
                };
                SETTINGS.store();
            },
        }),
        UiElement::FloatInput(FloatInput {
            label: Text { text: "Max Log Count" },
            input: f"{SETTINGS.archipelago_log_max_count}",
            onclick: fn(input: string) {},
            onchange: fn(input: string) {
                match input.parse_int() {
                    Result::Ok(count) => if 0 <= count && count <= 100 {
                        SETTINGS.archipelago_log_max_count = count;
                        SETTINGS.store();
                    },
                    Result::Err(e) => {},
                };
            },
        }),
        UiElement::FloatInput(FloatInput {
            label: Text { text: "Log Temporary Display Time (sec)" },
            input: f"{SETTINGS.archipelago_log_display_time_sec}",
            onclick: fn(input: string) {},
            onchange: fn(input: string) {
                match input.parse_int() {
                    Result::Ok(t) => if 0 <= t {
                        SETTINGS.archipelago_log_display_time_sec = t;
                        SETTINGS.store();
                    },
                    Result::Err(e) => {},
                };
            },
        }),
        UiElement::FloatInput(FloatInput {
            label: Text { text: "Log Display Width (0.2 - 1.0)" },
            input: f"{SETTINGS.archipelago_log_display_width}",
            onclick: fn(input: string) {},
            onchange: fn(input: string) {
                match input.parse_float() {
                    Result::Ok(size) => if 0.2 <= size && size <= 1.0 {
                        SETTINGS.archipelago_log_display_width = size;
                        SETTINGS.store();
                    },
                    Result::Err(e) => {},
                };
            },
        }),
        UiElement::Button(UiButton { label: Text { text: "--" }, onclick: fn(label: Text) {} }),
        UiElement::Chooser(Chooser {
            label: Text { text: "Add down-dash (certain minigames)" },
            options: List::of(
                Text { text: "Yes" },
                Text { text: "No" },
            ),
            selected: match SETTINGS.downward_dash_enabled {
                true => 0,
                false => 1,
            },
            onchange: fn(index: int) {
                match index {
                    0 => { SETTINGS.downward_dash_enabled = true; },
                    1 => { SETTINGS.downward_dash_enabled = false; },
                    _ => panic(f"unknown index {index}"),
                };
                SETTINGS.store();
            },
        }),
        UiElement::Chooser(Chooser {
            label: Text { text: "Rotate some minigame blocks" },
            options: List::of(
                Text { text: "Yes" },
                Text { text: "No" },
            ),
            selected: match SETTINGS.rotate_some_minigame_blocks {
                true => 0,
                false => 1,
            },
            onchange: fn(index: int) {
                match index {
                    0 => { SETTINGS.rotate_some_minigame_blocks = true; },
                    1 => { SETTINGS.rotate_some_minigame_blocks = false; },
                    _ => panic(f"unknown index {index}"),
                };
                SETTINGS.store();
            },
        }),
        UiElement::Button(UiButton { label: Text { text: "--" }, onclick: fn(label: Text) {} }),
        UiElement::Button(UiButton {
            label: Text { text: "Back" },
            onclick: fn(label: Text) { leave_ui(); },
        })
    ))
}

fn get_minigames_with_checks() -> List<string> {
    let minigames = List::new();

    if ARCHIPELAGO_STATE.unlock_vanilla_minigame && !ARCHIPELAGO_STATE.done_vanilla_minigame {
        minigames.push("Vanilla");
    }

    if ARCHIPELAGO_STATE.unlock_seeker_minigame && !ARCHIPELAGO_STATE.done_seeker_minigame {
        minigames.push("Seeker");
    }

    if ARCHIPELAGO_STATE.unlock_button_galore_minigame && !ARCHIPELAGO_STATE.done_button_galore_minigame {
        minigames.push("Button Galore");
    }

    if ARCHIPELAGO_STATE.unlock_OG_randomizer && !ARCHIPELAGO_STATE.done_OG_randomizer_minigame {
        minigames.push("OG Randomizer");
    }

    if ARCHIPELAGO_STATE.block_brawl_check_in_logic > 0 {
        minigames.push("Block Brawl");
    }

    if ARCHIPELAGO_STATE.unlock_climb_line && !ARCHIPELAGO_STATE.done_climb_line_minigame {
        minigames.push("Climb Line");
    }

    if ARCHIPELAGO_STATE.unlock_climb_spiral && !ARCHIPELAGO_STATE.done_climb_spiral_minigame {
        minigames.push("Climb Spiral");
    }

    if ARCHIPELAGO_STATE.unlock_climb_chaos && !ARCHIPELAGO_STATE.done_climb_chaos_minigame {
        minigames.push("Climb Chaos");
    }

    if ARCHIPELAGO_STATE.unlock_climb_narrow && !ARCHIPELAGO_STATE.done_climb_narrow_minigame {
        minigames.push("Climb Narrow");
    }

    if ARCHIPELAGO_STATE.block_blub_check_in_logic > 0 {
        minigames.push("Block Blub");
    }

    if ARCHIPELAGO_STATE.unlock_refunct_mountain_minigame && !ARCHIPELAGO_STATE.done_refunct_mountain_minigame {
        minigames.push("Refunct Mountain");
    }

    if ARCHIPELAGO_STATE.unlock_rando_mountain_minigame && !ARCHIPELAGO_STATE.done_rando_mountain_minigame {
        minigames.push("Rando Mountain");
    }

    if ARCHIPELAGO_STATE.unlock_funny_bridge_game_minigame && !ARCHIPELAGO_STATE.done_funny_bridge_game_minigame {
        minigames.push("Funny Bridge Game");
    }

    if ARCHIPELAGO_STATE.has_clique {
        if !ARCHIPELAGO_STATE.got_clique_cube || (ARCHIPELAGO_STATE.unlock_clique_button && !ARCHIPELAGO_STATE.done_clique_button) {
            minigames.push("Clique");
        }
    }

    if ARCHIPELAGO_STATE.unlock_custom_minigame && !ARCHIPELAGO_STATE.done_custom_minigame {
        minigames.push("Custom");
    }

    if ARCHIPELAGO_STATE.unlock_defunct_minigame && !ARCHIPELAGO_STATE.done_defunct_minigame {
        minigames.push("Defunct");
    }

    if ARCHIPELAGO_STATE.unlock_defunct_rando_minigame && !ARCHIPELAGO_STATE.done_defunct_rando_minigame {
        minigames.push("Defunct Rando");
    }

    if ARCHIPELAGO_STATE.unlock_relocate_minigame && !ARCHIPELAGO_STATE.done_relocate_minigame {
        minigames.push("Relocate");
    }
     
    if ARCHIPELAGO_STATE.object_rando_score < ARCHIPELAGO_STATE.object_rando_score_in_logic && !ARCHIPELAGO_STATE.object_rando_done {
        minigames.push("Object Rando");
    }

    if ARCHIPELAGO_STATE.unlock_memory_of_a_bird_minigame && !ARCHIPELAGO_STATE.done_memory_of_a_bird_minigame {
        minigames.push("Memory of a Bird");
    }

    if ARCHIPELAGO_STATE.unlock_trollfunct_minigame && !ARCHIPELAGO_STATE.done_trollfunct_minigame {
        minigames.push("Trollfunct");
    }

    minigames
}

fn create_list_of_minigames_with_checks(txt: string) -> List<ColorfulText> {
    let mut lines = List::new();
    for minigame in get_minigames_with_checks() {
        if minigame == "Block Brawl" {
            lines.push(ColorfulText {
                text:  f"\nBlock Brawl: {ARCHIPELAGO_STATE.block_brawl_check_in_logic} in logic",
                color: AP_COLOR_GREEN
            });
        } else if minigame == "Block Blub" {
            lines.push(ColorfulText {
                text:  f"\nBlock Blub: {ARCHIPELAGO_STATE.block_blub_check_in_logic} in logic",
                color: AP_COLOR_GREEN
            });
        } else {
            lines.push(ColorfulText {
                text:  f"\n{minigame}",
                color: AP_COLOR_GREEN
            });
        }
    }

    if lines.len() > 0 {
        let result = List::of(ColorfulText { text: txt, color: COLOR_WHITE });
        result.extend(lines);
        lines = result;
    }

    lines
}

fn create_archipelago_gamemodes_menu() -> Ui {
    let minigames_with_checks = get_minigames_with_checks();
    if minigames_with_checks.contains("Block Brawl") {
        minigames_with_checks.push("Block Brawl ALT");
    }

    let unlocked_checks = List::new();
    let unlocked = List::new();
    let locked = List::new();

    let make_gamemode_button: fn(UiButton, bool) = fn(button: UiButton, is_unlocked: bool) {
        let has_checks = minigames_with_checks.contains(button.label.text);
        let el = UiElement::ColorButton(UiColorButton {
            label: button.label,
            onclick: button.onclick,
            color_default: if has_checks { AP_COLOR_GREEN } else if is_unlocked { COLOR_WHITE } else { COLOR_DARK_GRAY },
            color_selected: if is_unlocked { AP_COLOR_CYAN } else { AP_COLOR_RED },
        });
        if has_checks {
            unlocked_checks.push(el)
        } else if is_unlocked {
            unlocked.push(el)
        } else {
            locked.push(el)
        }
    };

    let make_gamemode_chooser_button: fn(string, List<Text>, int, bool, bool, fn(int)) = fn(label: string, options: List<Text>, selected: int, is_unlocked: bool, show_label: bool, onclick: fn(int)) {
        let has_checks = minigames_with_checks.contains(label);
        let el = UiElement::ChooserButton(ChooserButton {
            label: Text { text: { if show_label { label } else { "" } } },
            suffix: Text { text: { if is_unlocked { "" } else { "(locked)" } } },
            color_default: if has_checks { AP_COLOR_GREEN } else if is_unlocked { COLOR_WHITE } else { COLOR_DARK_GRAY },
            color_selected: if is_unlocked { AP_COLOR_CYAN } else { AP_COLOR_RED },
            selected: selected,
            options: options,
            onchange: fn(index: int) {},
            onclick: onclick,
        });
        if has_checks {
            unlocked_checks.push(el);
        } else if is_unlocked {
            unlocked.push(el);
        } else {
            locked.push(el);
        }
    };

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_vanilla_minigame {
                "Vanilla"
            } else {
                "Vanilla (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_vanilla_minigame {
                // log("Vanilla game gamemode is locked!");
                return;
            }
            // log("Set gamemode to OG game");
            archipelago_init(1);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_vanilla_minigame);

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_button_galore_minigame {
                "Button Galore"
            } else {
                "Button Galore (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_button_galore_minigame {
                // log("Button Galore gamemode is locked!");
                return;
            }
            // log("Set gamemode to Button Galore");
            archipelago_init(2);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_button_galore_minigame);

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_seeker_minigame {
                "Seeker"
            } else {
                "Seeker (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_seeker_minigame {
                // log("Seeker gamemode is locked!");
                return;
            }
            // log("Set gamemode to Seeker");
            archipelago_init(3);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_seeker_minigame);

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_OG_randomizer {
                "OG Randomizer"
            } else {
                "OG Randomizer (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_OG_randomizer {
                // log("OG Randomizer gamemode is locked!");
                return;
            }
            // log("Set gamemode to OG Randomizer");
            archipelago_init(4);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_OG_randomizer);

    make_gamemode_chooser_button(
        "Block Brawl",
        List::of(
            Text { text: "Block Brawl" },
            Text { text: "Block Brawl ALT" },
        ),
        ARCHIPELAGO_STATE.block_brawl_mode,
        ARCHIPELAGO_STATE.unlock_block_brawl,
        false,
        fn(index: int) {
            if !ARCHIPELAGO_STATE.unlock_block_brawl {
                return;
            }
            ARCHIPELAGO_STATE.block_brawl_mode = index;
            archipelago_init(5);
            leave_ui();
        }
    );

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_climb_line {
                "Climb Line"
            } else {
                "Climb Line (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_climb_line {
                // log("Climb Line gamemode is locked!");
                return;
            }
            archipelago_init(6);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_climb_line);

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_climb_spiral {
                "Climb Spiral"
            } else {
                "Climb Spiral (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_climb_spiral {
                // log("Climb Spiral gamemode is locked!");
                return;
            }
            archipelago_init(7);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_climb_spiral);

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_climb_chaos {
                "Climb Chaos"
            } else {
                "Climb Chaos (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_climb_chaos {
                // log("Climb Chaos gamemode is locked!");
                return;
            }
            archipelago_init(8);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_climb_chaos);

    // UiElement::Button(UiButton {
    //     label: Text { text: "[test] Hillside Cave Secret" },
    //     onclick: fn(label: Text) {
    //         archipelago_init(9);
    //         leave_ui();
    //     },
    // }),

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_block_blub {
                "Block Blub"
            } else {
                "Block Blub (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_block_blub {
                // log("Block Blub gamemode is locked!");
                return;
            }
            // log("Set gamemode to Block Blub");
            archipelago_init(11);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_block_blub);

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_refunct_mountain_minigame {
                "Refunct Mountain"
            } else {
                "Refunct Mountain (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_refunct_mountain_minigame {
                // log("Refunct Mountain gamemode is locked!");
                return;
            }
            // log("Set gamemode to Refunct Mountain");
            archipelago_init(12);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_refunct_mountain_minigame);

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_rando_mountain_minigame {
                "Rando Mountain"
            } else {
                "Rando Mountain (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_rando_mountain_minigame {
                // log("Rando Mountain gamemode is locked!");
                return;
            }
            // log("Set gamemode to Rando Mountain");
            archipelago_init(13);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_rando_mountain_minigame);

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_climb_narrow {
                "Climb Narrow"
            } else {
                "Climb Narrow (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_climb_narrow {
                // log("Climb Narrow gamemode is locked!");
                return;
            }
            archipelago_init(14);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_climb_narrow);

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_funny_bridge_game_minigame {
                "Funny Bridge Game"
            } else {
                "Funny Bridge Game (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_funny_bridge_game_minigame {
                // log("Funny Bridge Game gamemode is locked!");
                return;
            }
            archipelago_init(16);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_funny_bridge_game_minigame);

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.has_clique {
                "Clique"
            } else {
                "Clique (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.has_clique {
                // log("Clique gamemode is locked!");
                return;
            }
            archipelago_init(17);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.has_clique);

    let custom_maps = Tas::list_maps();
    custom_maps.push("|preloaded| Heaven");
    custom_maps.push("|preloaded| Smol");
    let custom_maps_options = List::new();
    for map in custom_maps {
        custom_maps_options.push(Text { text: map });
    }
    make_gamemode_chooser_button(
        "Custom",
        custom_maps_options,
        0,
        ARCHIPELAGO_STATE.unlock_custom_minigame,
        true,
        fn(index: int) {
            if !ARCHIPELAGO_STATE.unlock_custom_minigame {
                return;
            }
            archipelago_init(18);
            let mut preloaded = false;
            let mut input = custom_maps.get(index).unwrap();
            if input == "|preloaded| Heaven" {
                preloaded = true;
                input = "heaven.rmap";
            }
            if input == "|preloaded| Smol" {
                preloaded = true;
                input = "smol.rmap";
            }

            MAP_EDITOR_STATE.map_name = input;
            Tas::abilities_set_swim(true);

            if preloaded {
                MAP_EDITOR_STATE.map = Tas::load_map_included(input);
                Tas::apply_map(MAP_EDITOR_STATE.map);
                ARCHIPELAGO_STATE.original_map = false;
            } else {
                if custom_maps.contains(input) {
                    MAP_EDITOR_STATE.map = Tas::load_map(input);
                    Tas::apply_map(MAP_EDITOR_STATE.map);
                    ARCHIPELAGO_STATE.original_map = false;
                } else {
                    MAP_EDITOR_STATE.map = Tas::current_map();
                }
            }
            // add_component(MAP_EDITOR_COMPONENT);
            MAP_EDITOR_STATE.mode = MapEditorMode::Play;
            // MOVEMENT_STATE.enable_fly = false;
            leave_ui();
            leave_ui();
            leave_ui();
        }
    );

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_defunct_minigame {
                "Defunct"
            } else {
                "Defunct (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_defunct_minigame {
                // log("Defunct gamemode is locked!");
                return;
            }
            // log("Set gamemode to Defunct");
            archipelago_init(19);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_defunct_minigame);

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_defunct_rando_minigame {
                "Defunct Rando"
            } else {
                "Defunct Rando (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_defunct_rando_minigame {
                // log("Defunct Rando gamemode is locked!");
                return;
            }
            // log("Set gamemode to Defunct Rando");
            archipelago_init(20);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_defunct_rando_minigame);
    
    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_relocate_minigame {
                "Relocate"
            } else {
                "Relocate (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.unlock_relocate_minigame {
                // log("Relocate gamemode is locked!");
                return;
            }
            // log("Set gamemode to Relocate");
            archipelago_init(21);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_relocate_minigame);
    
    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.object_rando_number_of_unlocks > 0 {
                "Object Rando"
            } else {
                "Object Rando (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !ARCHIPELAGO_STATE.object_rando_number_of_unlocks > 0 {
                // log("Object Rando gamemode is locked!");
                return;
            }
            // log("Set gamemode to Object Rando");
            archipelago_init(22);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.object_rando_number_of_unlocks > 0);

    make_gamemode_chooser_button(
        "Memory of a Bird",
        List::of(
            Text { text: "Memory of a Bird - AP version" },
            Text { text: "Memory of a Bird - 200IQ" },
            Text { text: "Memory of a Bird - 2000IQ" },
            Text { text: "Memory of a Bird - 20000IQ" },
        ),
        0,
        ARCHIPELAGO_STATE.unlock_memory_of_a_bird_minigame,
        false,
        fn(index: int) {
            if !ARCHIPELAGO_STATE.unlock_memory_of_a_bird_minigame {
                return;
            }
            ARCHIPELAGO_STATE.memory_of_a_bird_mode = index;
            if index == 0 {
                ARCHIPELAGO_STATE.memory_of_a_bird_number_buttons = 3;
            }
            if index == 1 {
                ARCHIPELAGO_STATE.memory_of_a_bird_number_buttons = 5;
            }
            if index == 2 {
                ARCHIPELAGO_STATE.memory_of_a_bird_number_buttons = 8;
            }
            if index == 3 {
                ARCHIPELAGO_STATE.memory_of_a_bird_number_buttons = 15;
            }
            archipelago_init(23);
            leave_ui();
        }
    );

    make_gamemode_button(UiButton {
        label: Text { text: {
            if ARCHIPELAGO_STATE.unlock_trollfunct_minigame {
                "Trollfunct"
            } else {
                "Trollfunct (locked)"
            }
        } },
        onclick: fn(label: Text) {
            if !true {
                // log("Trollfunct gamemode is locked!");
                return;
            }
            // log("Set gamemode to Trollfunct");
            archipelago_init(24);
            leave_ui();
        },
    }, ARCHIPELAGO_STATE.unlock_trollfunct_minigame);

    let elems = List::of(
        UiElement::ColorButton(UiColorButton {
            label: Text { text: {
                "Move rando (main)"
            } },
            onclick: fn(label: Text) {
                // log("Set gamemode to main game");
                archipelago_init(0);
                leave_ui();
            },
            color_default: AP_COLOR_REFUNCT,
            color_selected: AP_COLOR_CYAN,
        }),
    );
    elems.extend(unlocked_checks);
    elems.extend(unlocked);
    elems.extend(locked);
    elems.extend(List::of(
        // UiElement::ColorButton(UiColorButton {
        //     label: Text { text: "[TEST] Frogger" },
        //     onclick: fn(label: Text) {
        //         archipelago_init(10);
        //         leave_ui();
        //     },
        //     color_default: AP_COLOR_CYAN,
        //     color_selected: COLOR_GREEN,
        // }),
        // UiElement::ColorButton(UiColorButton {
        //     label: Text { text: "[TEST] Block Beat" },
        //     onclick: fn(label: Text) {
        //         archipelago_init(15);
        //         leave_ui();
        //     },
        //     color_default: AP_COLOR_CYAN,
        //     color_selected: COLOR_GREEN,
        // }),
        UiElement::ColorButton(UiColorButton {
            label: Text { text: "Back" },
            onclick: fn(label: Text) { leave_ui(); },
            color_default: COLOR_WHITE,
            color_selected: AP_COLOR_RED,
        }),
    ));

    Ui::new("Select Game Mode:", elems)
}

fn get_status_text_lines() -> List<ColorfulText> {  
    let lines = List::new();

    if INPUT_MODE_IS_UI_ONLY {
        List::extend(lines, List::of(
            ColorfulText { text: "Movement input disabled\n", color: AP_COLOR_RED },
            ColorfulText { text: "Press F1 to enable movement input", color: AP_COLOR_RED },
            ColorfulText { text: "\n\n", color: AP_COLOR_RED },
        ));
    }

    if !ARCHIPELAGO_STATE.ap_connected {
        return List::of(
            ColorfulText { text: f"\n\nMOD VERSION {ARCHIPELAGO_STATE.mod_version}.\n", color: AP_COLOR_RED },
            ColorfulText { text: "CONNECTING...\n", color: AP_COLOR_RED },
            ColorfulText { text: "If this takes more than a few seconds, something's probably wrong.\n", color: AP_COLOR_RED },
            ColorfulText { text: "Check your login info and refresh your room.", color: AP_COLOR_RED }
        );
    }

    List::extend(lines, match ARCHIPELAGO_STATE.started {
        0 => List::of(
            ColorfulText { text: "Archipelago Randomizer\n", color: COLOR_WHITE },
            ColorfulText { text: "Press new game (in Refunct menu).\n", color: AP_COLOR_CYAN },
        ),
        1 => List::of(
            ColorfulText { text: "Archipelago Randomizer\n", color: COLOR_WHITE },
            ColorfulText { text: "Touch a platform to start!\n", color: AP_COLOR_CYAN },
        ),
        _ => match ARCHIPELAGO_STATE.gamemode {
            0 => get_move_rando_status_lines(),
            1 => List::of(
                ColorfulText { text: "Archipelago - Vanilla\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Press the buttons!", color: AP_COLOR_CYAN },
                ColorfulText { text: f"\nProgress: {ARCHIPELAGO_STATE.progress_vanilla_minigame}", color: COLOR_WHITE },
            ),
            2 => List::of(
                ColorfulText { text: "Archipelago - Button Galore\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Press the buttons!", color: AP_COLOR_CYAN },
                ColorfulText { text: f"\nProgress: {ARCHIPELAGO_STATE.progress_button_galore_minigame}", color: COLOR_WHITE },
            ),
            3 => List::of(
                ColorfulText { text: "Archipelago - Seeker\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Find the empty platforms!\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"\nProgress: {ARCHIPELAGO_STATE.progress_seeker_minigame}", color: COLOR_WHITE },
            ),
            4 => List::of(
                ColorfulText { text: "Archipelago - OG Randomizer\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Press the buttons!", color: AP_COLOR_CYAN },
                ColorfulText { text: f"\nProgress: {ARCHIPELAGO_STATE.progress_OG_randomizer_minigame}", color: COLOR_WHITE },
            ),
            5 => List::of(
                ColorfulText { text: "Archipelago - Block Brawl\n", color: COLOR_WHITE },
                ColorfulText { text: "[T to toggle] ", color: COLOR_WHITE },
                ColorfulText { text: "Wall Jump  ", color: if SETTINGS.block_brawl_dash_instead { AP_COLOR_RED } else { COLOR_GREEN } },
                ColorfulText { text: "Dash\n", color: if SETTINGS.block_brawl_dash_instead { COLOR_GREEN } else { AP_COLOR_RED } },

                ColorfulText { text: "Goal: cubes => points => checks!", color: AP_COLOR_GREEN },
                ColorfulText { text: f"\n\nNew game => new layout + cubes\nScores will be saved", color: COLOR_WHITE},

                ColorfulText { text: f"\n\nCurrent scores: ", color: COLOR_WHITE },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.score_block_brawl_reds:4} ", color: AP_COLOR_RED },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.score_block_brawl_blues:4} ", color: AP_COLOR_CYAN },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.score_block_brawl_greens:4} ", color: AP_COLOR_GREEN },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.score_block_brawl_yellows:4} ", color: AP_COLOR_YELLOW },

                ColorfulText { text: f"\nScore in logic: ", color: COLOR_WHITE },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.in_logic_block_brawl_reds:4} ", color: AP_COLOR_RED },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.in_logic_block_brawl_blues:4} ", color: AP_COLOR_CYAN },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.in_logic_block_brawl_greens:4} ", color: AP_COLOR_GREEN },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.in_logic_block_brawl_yellows:4} ", color: AP_COLOR_YELLOW },
                ColorfulText { text: f"\nCubes collected: {ARCHIPELAGO_STATE.block_brawl_cubes_collected} / {ARCHIPELAGO_STATE.block_brawl_cubes_total}", color: COLOR_WHITE },

                ColorfulText { text: f"\nCombo: next cube is worth {ARCHIPELAGO_STATE.score_for_next_block_brawl} pts", color: COLOR_WHITE },
            ),
            6 => List::of(
                ColorfulText { text: "Archipelago - Climb Line\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Reach 100m!\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"Current height: {ARCHIPELAGO_STATE.climb_current_height:3.0}m\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"Highest: {ARCHIPELAGO_STATE.climb_line_highscore:3.0}m", color: AP_COLOR_CYAN },
            ),
            7 => List::of(
                ColorfulText { text: "Archipelago - Climb Spiral\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Reach 100m!\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"Current height: {ARCHIPELAGO_STATE.climb_current_height:3.0}m\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"Highest: {ARCHIPELAGO_STATE.climb_spiral_highscore:3.0}m", color: AP_COLOR_CYAN },
            ),
            8 => List::of(
                ColorfulText { text: "Archipelago - Climb Chaos\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Reach 100m!\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"Current height: {ARCHIPELAGO_STATE.climb_current_height:3.0}m\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"Highest: {ARCHIPELAGO_STATE.climb_chaos_highscore:3.0}m", color: AP_COLOR_CYAN },
            ),
            10 => List::of(
                ColorfulText { text: "Archipelago - Frogger\n", color: COLOR_WHITE },
                ColorfulText { text: "UNTESTED MINIGAME\n", color: AP_COLOR_RED },
                ColorfulText { text: "WITH NO CHECKS\n", color: AP_COLOR_RED },
            ),
            11 => List::of(
                ColorfulText { text: "Archipelago - Block Blub\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: cubes => points => checks!", color: AP_COLOR_GREEN },
                ColorfulText { text: f"\n\nNew game => new layout + cubes\nScores will be saved", color: COLOR_WHITE},

                ColorfulText { text: f"\n\nCurrent scores: ", color: COLOR_WHITE },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.score_block_blub_reds:4} ", color: AP_COLOR_RED },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.score_block_blub_blues:4} ", color: AP_COLOR_CYAN },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.score_block_blub_greens:4} ", color: AP_COLOR_GREEN },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.score_block_blub_yellows:4} ", color: AP_COLOR_YELLOW },

                ColorfulText { text: f"\nScore in logic: ", color: COLOR_WHITE },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.in_logic_block_blub_reds:4} ", color: AP_COLOR_RED },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.in_logic_block_blub_blues:4} ", color: AP_COLOR_CYAN },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.in_logic_block_blub_greens:4} ", color: AP_COLOR_GREEN },
                ColorfulText { text: f"{ARCHIPELAGO_STATE.in_logic_block_blub_yellows:4} ", color: AP_COLOR_YELLOW },
                ColorfulText { text: f"\nCubes collected: {ARCHIPELAGO_STATE.block_blub_cubes_collected} / {ARCHIPELAGO_STATE.block_blub_cubes_total}", color: COLOR_WHITE },

                ColorfulText { text: f"\nCombo: next cube is worth {ARCHIPELAGO_STATE.score_for_next_block_blub} pts", color: COLOR_WHITE },
            ),
            12 => List::of(
                ColorfulText { text: "Archipelago - Refunct Mountain\n", color: COLOR_WHITE }, 
                ColorfulText { text: "Goal: Press the buttons!\n", color: AP_COLOR_CYAN },
                ColorfulText { text: "✔ Jump  ✔ Jump Pads  ✔ Dash (jump/E)", color: AP_COLOR_GREEN },
                ColorfulText { text: f"\nProgress: {ARCHIPELAGO_STATE.progress_refunct_mountain_minigame}", color: COLOR_WHITE },
            ),
            13 => List::of(
                ColorfulText { text: "Archipelago - Rando Mountain\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Press the buttons!\n", color: AP_COLOR_CYAN },
                ColorfulText { text: "✔ Jump  ✔ Dash (jump/E)\n", color: AP_COLOR_GREEN },
                ColorfulText { text: if ARCHIPELAGO_STATE.rando_mountain_can_swim { "✔ Swim" } else { "✖ Swim" }, color: if ARCHIPELAGO_STATE.rando_mountain_can_swim { AP_COLOR_GREEN } else { AP_COLOR_RED } },
                ColorfulText { text: "  ✖ Anything else", color: AP_COLOR_RED },
                ColorfulText { text: f"\nProgress: {ARCHIPELAGO_STATE.progress_rando_mountain_minigame}", color: COLOR_WHITE },
            ),
            14 => List::of(
                ColorfulText { text: "Archipelago - Climb Narrow\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Reach 100m!\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"Current height: {ARCHIPELAGO_STATE.climb_current_height:3.0}m\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"Highest: {ARCHIPELAGO_STATE.climb_narrow_highscore:3.0}m", color: AP_COLOR_CYAN },
            ),
            15 => List::of(
                ColorfulText { text: "Archipelago - Beat Block\n", color: COLOR_WHITE },
                ColorfulText { text: "UNTESTED MINIGAME\n", color: AP_COLOR_RED },
                ColorfulText { text: "WITH NO CHECKS\n", color: AP_COLOR_RED },
            ),
            16 => List::of(
                ColorfulText { text: "Archipelago - Funny Bridge Game \n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: get the cube!\n", color: AP_COLOR_CYAN },
            ),
            17 => List::of(
                ColorfulText { text: "Archipelago - Clique\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Press the button!\n", color: AP_COLOR_CYAN },
                
                ColorfulText { text: if ARCHIPELAGO_STATE.got_clique_cube { "✔ Got Cube  \n" } else { "✖ Got Cube  \n" }, color: if ARCHIPELAGO_STATE.got_clique_cube { AP_COLOR_GREEN } else { AP_COLOR_RED } },
                ColorfulText { text: if ARCHIPELAGO_STATE.unlock_clique_button { "✔ Button Unlocked  \n" } else { "✖ Button Unlocked  \n" }, color: if ARCHIPELAGO_STATE.unlock_clique_button { AP_COLOR_GREEN } else { AP_COLOR_RED } },
                ColorfulText { text: if ARCHIPELAGO_STATE.done_clique_button { "✔ Pressed Button  \n" } else { "✖ Pressed Button  \n" }, color: if ARCHIPELAGO_STATE.done_clique_button { AP_COLOR_GREEN } else { AP_COLOR_RED } },
            ),
            18 => List::of(
                ColorfulText { text: "Archipelago - Custom\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Press the buttons!\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"Playing custom map {MAP_EDITOR_STATE.map_name}", color: AP_COLOR_GREEN },
                ColorfulText { text: f"\nProgress: {ARCHIPELAGO_STATE.progress_custom_minigame}", color: COLOR_WHITE },
            ),
            19 => List::of(
                ColorfulText { text: "Archipelago - Defunct\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Press the buttons!\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"\nProgress: {ARCHIPELAGO_STATE.progress_defunct_minigame}", color: COLOR_WHITE },
            ),
            20 => List::of(
                ColorfulText { text: "Archipelago - Defunct Rando\n", color: COLOR_WHITE },
                ColorfulText { text: "Goal: Press the buttons!\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"\nProgress: {ARCHIPELAGO_STATE.progress_defunct_rando_minigame}", color: COLOR_WHITE },
            ),
            21 => List::of(
                ColorfulText { text: "Archipelago - Relocate\n", color: COLOR_WHITE },
                ColorfulText { text: "Recreate the exact picture:\n", color: AP_COLOR_CYAN },
                ColorfulText { text: "Find the exact location and camera orientation\n", color: AP_COLOR_CYAN },
                ColorfulText { text: "Press T to submit..\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"\nProgress: {ARCHIPELAGO_STATE.progress_relocate_minigame}", color: COLOR_WHITE },
            ),
            22 => List::of(
                ColorfulText { text: "Archipelago - Object Rando\n", color: COLOR_WHITE },
                ColorfulText { text: "Touch all platforms & cubes!\n", color: AP_COLOR_CYAN },
                ColorfulText { text: "Platform = 1pt  Cube = 5pts\n", color: AP_COLOR_CYAN },
                ColorfulText { text: "✖ Swim", color: AP_COLOR_RED },
                ColorfulText { text: "  ✔ Anything else\n", color: AP_COLOR_GREEN },
                ColorfulText { text: f"\nScore: {ARCHIPELAGO_STATE.object_rando_score}", color: COLOR_WHITE },
                ColorfulText { text: f"\nNext check: {ARCHIPELAGO_STATE.object_rando_next_check}", color: COLOR_WHITE },
                ColorfulText { text: f"\nIn logic: {ARCHIPELAGO_STATE.object_rando_score_in_logic}", color: COLOR_WHITE },
            ),
            23 => List::of(
                ColorfulText { text: "Archipelago - Memory oa Bird\n", color: COLOR_WHITE },
                ColorfulText { text: "Push the correct buttons!\n", color: AP_COLOR_CYAN },
                ColorfulText { text: 
                        if ARCHIPELAGO_STATE.score_memory_of_a_bird_minigame >= 0 {
                            f"Buttons: {ARCHIPELAGO_STATE.score_memory_of_a_bird_minigame}/{ARCHIPELAGO_STATE.memory_of_a_bird_number_buttons}"
                        } else {
                            "FAILED! Wrong button, restart!\nLook carefully which\nbuttons to press at the start!"
                        }
                    , color: COLOR_WHITE },
            ),
            24 => List::of(
                ColorfulText { text: "Archipelago - Trollfunct\n", color: COLOR_WHITE },
                ColorfulText { text: "Just hit the buttons lol\n", color: AP_COLOR_CYAN },
                ColorfulText { text: f"\nProgress: {ARCHIPELAGO_STATE.progress_trollfunct_minigame}", color: COLOR_WHITE },
            ),

            _ => List::of(
                ColorfulText { text: "Archipelago\n", color: COLOR_WHITE },
                ColorfulText { text: "Unknown Gamemode", color: AP_COLOR_RED },
            ),
        }
    });

    let warplist = List::of(5,6,7,8,10,14,19,20,22);
    if warplist.contains(ARCHIPELAGO_STATE.gamemode) {
        if ARCHIPELAGO_STATE.r_count > 0 {
            let tttt = f"\n[{ARCHIPELAGO_STATE.r_count}/10]: warp to start";
            lines.push(ColorfulText { text: tttt, color: AP_COLOR_RED });
        } else {
            lines.push(ColorfulText { text: "\nHold R: warp to start", color: COLOR_WHITE });
        }
    }

    let mut txt = "\nChecks in:";
    if ARCHIPELAGO_STATE.gamemode == 0 {
        txt = "\n\nMinigames with checks:";
    }
    
    if (ARCHIPELAGO_STATE.gamemode != 0 || ARCHIPELAGO_STATE.started == 0) && ARCHIPELAGO_STATE.grass >= 0 {
        lines.push(ColorfulText {
            text:  f"\n\n[Grass {ARCHIPELAGO_STATE.grass}/{ARCHIPELAGO_STATE.required_grass}] ",
            color: if ARCHIPELAGO_STATE.grass >= ARCHIPELAGO_STATE.required_grass { AP_COLOR_GREEN } else { AP_COLOR_CYAN }
        });
    }
    lines.extend(create_list_of_minigames_with_checks(txt));
    

    if ARCHIPELAGO_STATE.apworld_version != ARCHIPELAGO_STATE.mod_version && 
        ARCHIPELAGO_STATE.apworld_version != ARCHIPELAGO_STATE.mod_version.slice(0,-1) &&
        ARCHIPELAGO_STATE.apworld_version.slice(0,-1) != ARCHIPELAGO_STATE.mod_version {
        lines.push(ColorfulText {
            text:  "\n\nVERSION MISMATCH",
            color: AP_COLOR_RED
        });
        lines.push(ColorfulText {
            text:  f"\nMOD: {ARCHIPELAGO_STATE.mod_version}, APWORLD: {ARCHIPELAGO_STATE.apworld_version}",
            color: AP_COLOR_RED
        });
    }else{
        if ARCHIPELAGO_STATE.started == 0 {
            lines.push(ColorfulText {
                text:  f"\n\nVersion {ARCHIPELAGO_STATE.mod_version}",
                color: COLOR_WHITE
            });
        }
    }
    lines
}

fn get_move_rando_status_lines() -> List<ColorfulText> {
    let goal = 
        if ARCHIPELAGO_STATE.goal_known { 
            f"{if ARCHIPELAGO_STATE.goal_t == "B" {"Button"} else {"Platform"}} {ARCHIPELAGO_STATE.goal_c}-{ARCHIPELAGO_STATE.goal_p}" 
        } else { 
            "????"
        };

    let ledge_grab_state = if ARCHIPELAGO_STATE.ledge_grab { "✔" } else { "✖" };
    let wall_jump_state = if ARCHIPELAGO_STATE.wall_jump >= 2 { "∞" } else if ARCHIPELAGO_STATE.wall_jump == 1 { "1" } else { "✖" };
    let jump_pads_state = if ARCHIPELAGO_STATE.jump_pads { "✔" } else { "✖" };
    let swim_state = if ARCHIPELAGO_STATE.swim { "✔" } else { "✖" };
    let lifts_state = if ARCHIPELAGO_STATE.lifts { "✔" } else { "✖" };
    let pipes_state = if ARCHIPELAGO_STATE.pipes { "✔" } else { "✖" };
    let regular_cubes = if ARCHIPELAGO_STATE.cubes_options == 0 || (ARCHIPELAGO_STATE.cubes_options == 1 && ARCHIPELAGO_STATE.red_cubes_bag) { "✔" } else { "✖" };
    let extra_cubes = if ARCHIPELAGO_STATE.extra_cubes_options == 0 || (ARCHIPELAGO_STATE.extra_cubes_options == 1 && ARCHIPELAGO_STATE.red_cubes_bag) || (ARCHIPELAGO_STATE.extra_cubes_options == 2 && ARCHIPELAGO_STATE.green_cubes_bag) { "✔" } else { "✖" };

    let lines = List::of(
        ColorfulText { text: "Archipelago - Move Rando\nGoals\n", color: COLOR_WHITE },
        ColorfulText {
            text:  f"Get Grass: {ARCHIPELAGO_STATE.grass}/{ARCHIPELAGO_STATE.required_grass}\n",
            color: if ARCHIPELAGO_STATE.grass >= ARCHIPELAGO_STATE.required_grass { AP_COLOR_GREEN } else { AP_COLOR_CYAN }
        },
        ColorfulText {
            text:  f"Go to {goal}\n\n",
            color: if ARCHIPELAGO_STATE.has_goaled { AP_COLOR_GREEN } else { AP_COLOR_CYAN }
        },
        ColorfulText { text: "Abilities\n", color: COLOR_WHITE },
        ColorfulText {
            text:  f"{ledge_grab_state} Ledge Grab  ",
            color: if ARCHIPELAGO_STATE.ledge_grab  { AP_COLOR_GREEN } else { AP_COLOR_RED }
        },
        ColorfulText {
            text:  f"{jump_pads_state} Jump Pads\n",
            color: if ARCHIPELAGO_STATE.jump_pads { AP_COLOR_GREEN } else { AP_COLOR_RED }
        },
        ColorfulText {
            text:  if ARCHIPELAGO_STATE.wall_jump >= 2 { f"{wall_jump_state} Wall Jumps  " } else { f"{wall_jump_state} Wall Jump   " },
            color: if ARCHIPELAGO_STATE.wall_jump >= 2 { AP_COLOR_GREEN } else if ARCHIPELAGO_STATE.wall_jump == 1 { AP_COLOR_YELLOW } else { AP_COLOR_RED }
        },
        ColorfulText {
            text:  f"{swim_state} Swim\n",
            color: if ARCHIPELAGO_STATE.swim { AP_COLOR_GREEN } else { AP_COLOR_RED }
        },
        ColorfulText {
            text:  f"{lifts_state} Lifts       ",
            color: if ARCHIPELAGO_STATE.lifts { AP_COLOR_GREEN } else { AP_COLOR_RED }
        },
        ColorfulText {
            text:  f"{pipes_state} Pipes",
            color: if ARCHIPELAGO_STATE.pipes { AP_COLOR_GREEN } else { AP_COLOR_RED }
        },
    );
    if ARCHIPELAGO_STATE.cubes_options != 9 || ARCHIPELAGO_STATE.extra_cubes_options != 9 {
        lines.push(
            ColorfulText {
                text:  if ARCHIPELAGO_STATE.cubes_options != 9 { f"\n{regular_cubes} Cubes       " } else { "\n              " },
                color: if ARCHIPELAGO_STATE.cubes_options == 0 || (ARCHIPELAGO_STATE.cubes_options == 1 && ARCHIPELAGO_STATE.red_cubes_bag) { AP_COLOR_GREEN } else { AP_COLOR_RED }
            }
        );
        lines.push(
            ColorfulText {
                text:  if ARCHIPELAGO_STATE.extra_cubes_options != 9 { f"{extra_cubes} Ext Cubes" } else { "           " },
                color: if ARCHIPELAGO_STATE.extra_cubes_options == 0 || (ARCHIPELAGO_STATE.extra_cubes_options == 1 && ARCHIPELAGO_STATE.red_cubes_bag) || (ARCHIPELAGO_STATE.extra_cubes_options == 2 && ARCHIPELAGO_STATE.green_cubes_bag) { AP_COLOR_GREEN } else { AP_COLOR_RED }
            }
        );
    }
    lines
}

fn archipelago_hud_text(text: string) -> string {
    if SETTINGS.archipelago_display_style != ArchipelagoDisplayStyle::Classic { return text; }

    let mut hud_text = "";
    for line in get_status_text_lines() {
        let text = line.text;
        hud_text = f"{hud_text}{text}";
    }
    hud_text
}


fn archipelago_draw_player_names() {
    let camera = Tas::get_location();
    for key in ARCHIPELAGO_STATE.multiplayer_info.keys() {
        let data = ARCHIPELAGO_STATE.multiplayer_info.get(key).unwrap();
        let loc = data.current_location;
        // platforms are 250 units tall per unit of size, centered on their location
        let platform_top = loc.z + OTHER_PLAYER_PLATFORM_Z_OFFSET + OTHER_PLAYER_PLATFORM_SIZE.z * 125.;
        let pos = Vector { x: loc.x, y: loc.y, z: platform_top };
        let player = get_team_player(data.slot);
        let name = player.alias;
        let text = List::of(ColorfulText { text: name, color: COLOR_WHITE });

        archipelago_draw_label(text, pos);
    }
}

// gap in pixels between the label position and the bottom of the label
static LABEL_PIXEL_GAP = 8.;
static LABEL_PADDING = 5.;

// label are drawn at the normal UI scale at this distance, scaled inversely with distance and clamped
static LABEL_REFERENCE_DISTANCE = 1500.;
static LABEL_MIN_SCALE = 0.5;
static LABEL_MAX_SCALE = 1.5;

fn archipelago_draw_label(text: List<ColorfulText>, loc: Vector) {
    archipelago_draw_scaled_label(text, loc, SETTINGS.ui_scale)
}

fn archipelago_draw_scaled_label(text: List<ColorfulText>, loc: Vector, scale: float) {
    let viewport = Tas::get_viewport_size();
    let viewport_width = viewport.width.to_float();
    let viewport_height = viewport.height.to_float();

    let camera = Tas::get_location();

    let pos = Tas::project(loc);
    // z is 0 when the location is behind the camera
    if pos.z <= 0. {
        return;
    }
    if pos.x < 0. || pos.x > viewport_width || pos.y < 0. || pos.y > viewport_height {
        return;
    }

    let dx = loc.x - camera.x;
    let dy = loc.y - camera.y;
    let dz = loc.z - camera.z;
    let distance = float::sqrt(dx * dx + dy * dy + dz * dz);
    let factor = float::min(LABEL_MAX_SCALE, float::max(LABEL_MIN_SCALE, LABEL_REFERENCE_DISTANCE / float::max(distance, 1.)));
    let padding = LABEL_PADDING * factor;
    let y = pos.y - LABEL_PIXEL_GAP - padding;
    ap_draw_colorful_text_scaled(text, AP_COLOR_GRAY_BG, pos.x, y, Anchor::BottomCenter, padding, scale * factor);
}

fn archipelago_hud_color_coded() {
    if ARCHIPELAGO_STATE.hide_ui {
        return;
    }
    let viewport = Tas::get_viewport_size();
    let w = viewport.width.to_float();
    let h = viewport.height.to_float();

    if SETTINGS.player_names_enabled {
        archipelago_draw_player_names();
    }

    if SETTINGS.platform_display_enabled {

        let player_loc = Tas::get_location();
        let player_vel = Tas::get_velocity();
        let platform_text = match ARCHIPELAGO_STATE.last_platform_c {
            Option::Some(cluster) => {
                let platform = ARCHIPELAGO_STATE.last_platform_p.unwrap();
                f"Last Platform: {cluster}-{platform}"
            },
            Option::None => "Last Platform: ??-??"
        };

        let line = List::of(ColorfulText { text: platform_text, color: COLOR_WHITE });
        let anchor = SETTINGS.platform_display_position;
        match anchor {
            Anchor::TopLeft => {
                // Make sure we don't overlap with the menu
                let text_y = match UI_STACK.last() {
                    Option::Some(ui) => {
                        let size = Tas::get_text_size("x", SETTINGS.ui_scale);
                        let line_height = size.height;

                        let elements = ui.elements;
                        line_height * (elements.len().to_float() + 1.5)
                    },
                    Option::None => 0.0,
                };

                ap_draw_colorful_text(line, AP_COLOR_GRAY_BG, 5.0, text_y, anchor, 5.0);
            },
            Anchor::TopCenter    => { ap_draw_colorful_text(line, AP_COLOR_GRAY_BG, w/2.0, 5.0, anchor, 5.0); },
            Anchor::TopRight     => { ap_draw_colorful_text(line, AP_COLOR_GRAY_BG, w, 5.0, anchor, 5.0); },
            Anchor::CenterRight  => { ap_draw_colorful_text(line, AP_COLOR_GRAY_BG, w, h/2.0, anchor, 5.0); },
            Anchor::BottomRight  => { ap_draw_colorful_text(line, AP_COLOR_GRAY_BG, w, h, anchor, 5.0); },
            Anchor::BottomCenter => { ap_draw_colorful_text(line, AP_COLOR_GRAY_BG, w/2.0, h, anchor, 5.0); },
            Anchor::BottomLeft   => { ap_draw_colorful_text(line, AP_COLOR_GRAY_BG, 5.0, h, anchor, 5.0); },
            Anchor::CenterLeft   => { ap_draw_colorful_text(line, AP_COLOR_GRAY_BG, 5.0, h/2.0, anchor, 5.0); },
            Anchor::BottomishCenter   => { ap_draw_colorful_text(line, AP_COLOR_GRAY_BG, w/2.0, 4.0*h/5.0, anchor, 5.0); },

            pos => panic(f"unknown/invalid archipelago display position: {pos}"),
        };
    }

    if SETTINGS.archipelago_display_style != ArchipelagoDisplayStyle::ColorCoded { return; }

    let lines = get_status_text_lines();
    let anchor = SETTINGS.archipelago_display_position;
    match anchor {
        Anchor::TopLeft => {
            // Make sure we don't overlap with the menu
            let text_y = match UI_STACK.last() {
                Option::Some(ui) => {
                    let size = Tas::get_text_size("x", SETTINGS.ui_scale);
                    let line_height = size.height;

                    let elements = ui.elements;
                    line_height * (elements.len().to_float() + 1.5)
                },
                Option::None => 0.0,
            };

            ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, 5.0, text_y, anchor, 5.0);
        },
        Anchor::TopCenter    => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, w/2.0, 5.0, anchor, 5.0); },
        Anchor::TopRight     => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, w, 5.0, anchor, 5.0); },
        Anchor::CenterRight  => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, w, h/2.0, anchor, 5.0); },
        Anchor::BottomRight  => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, w, h, anchor, 5.0); },
        Anchor::BottomCenter => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, w/2.0, h, anchor, 5.0); },
        Anchor::BottomLeft   => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, 5.0, h, anchor, 5.0); },
        Anchor::CenterLeft   => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, 5.0, h/2.0, anchor, 5.0); },

        pos => panic(f"unknown/invalid archipelago display position: {pos}"),
    };

    if ARCHIPELAGO_STATE.started == 0 {
        let anchor2 = Anchor::BottomishCenter;
        let lines2 = List::new();
        lines2.push(ColorfulText { text: "Press New Game from the Refunct menu to start.\n", color: COLOR_WHITE });
        lines2.push(ColorfulText { text: "You can change gamemode in the 'm' menu.", color: COLOR_WHITE });
        ap_draw_colorful_text(lines2, AP_COLOR_GRAY_BG, w/2.0, 4.0*h/5.0, anchor2, 5.0);
    }
    
}

fn ap_draw_colorful_text(text_list: List<ColorfulText>, background_color: Color, x_pos: float, y_pos: float, anchor: Anchor, padding: float) {
    ap_draw_colorful_text_scaled(text_list, background_color, x_pos, y_pos, anchor, padding, SETTINGS.ui_scale);
}

fn ap_draw_colorful_text_scaled(text_list: List<ColorfulText>, background_color: Color, x_pos: float, y_pos: float, anchor: Anchor, padding: float, scale: float) {
    // Pre-process the lines
    let mut all_text = "";
    for text in text_list {
        all_text = f"{all_text}{text.text}";
    }
    let lines = all_text.split("\n");

    let mut text_width = 0.0;
    for line in lines {
        let text_size = Tas::get_text_size(line, scale);
        text_width = float::max(text_size.width, text_width);
    }

    let _size = Tas::get_text_size("TEST", scale);
    let line_height = _size.height;
    let text_height = line_height * lines.len().to_float();

    let mut x_start = 0.0;
    let mut y_start = 0.0;
    match anchor {
        Anchor::TopLeft      => { x_start = x_pos;                  y_start = y_pos; },
        Anchor::TopCenter    => { x_start = x_pos - text_width/2.0; y_start = y_pos; },
        Anchor::TopRight     => { x_start = x_pos - text_width;     y_start = y_pos; },
        Anchor::CenterLeft   => { x_start = x_pos;                  y_start = y_pos - text_height/2.0; },
        Anchor::Center       => { x_start = x_pos - text_width/2.0; y_start = y_pos - text_height/2.0; },
        Anchor::CenterRight  => { x_start = x_pos - text_width;     y_start = y_pos - text_height/2.0; },
        Anchor::BottomLeft   => { x_start = x_pos;                  y_start = y_pos - text_height; },
        Anchor::BottomCenter => { x_start = x_pos - text_width/2.0; y_start = y_pos - text_height; },
        Anchor::BottomRight  => { x_start = x_pos - text_width;     y_start = y_pos - text_height; },
        Anchor::BottomishCenter => { x_start = x_pos - text_width/2.0; y_start = y_pos - 4.0 * text_height/5.0; },
    };

    Tas::draw_rect(background_color,
        x_start - padding, y_start - padding,
        text_width + padding*2.0, text_height + padding*2.0);

    let mut x = x_start;
    let mut y = y_start;
    for text in text_list {
        let lines = text.text.split("\n");
        let mut i = 0;
        while i < lines.len() {
            let line = lines.get(i).unwrap();
            if line != "" {
                Tas::draw_text(DrawText {
                    text: line, color: text.color,
                    x: x, y: y, scale: scale, scale_position: false
                });
                let text_size = Tas::get_text_size(line, scale);
                x += text_size.width;
            }

            i += 1;
            if i != lines.len() {
                // The last line didn't end in a newline character
                x = x_start;
                y += line_height;
            }
        }
    }
}

fn archipelago_disconnected_info_hud() {
    if ARCHIPELAGO_STATE.hide_ui {
        return;
    }
    let viewport = Tas::get_viewport_size();
    let w = viewport.width.to_float();
    let h = viewport.height.to_float();
    let lines = List::new();
    if INPUT_MODE_IS_UI_ONLY {
        lines.push(ColorfulText { text: "Movement input disabled\n", color: AP_COLOR_RED });
        lines.push(ColorfulText { text: "Press F1 to enable movement input\n\n", color: AP_COLOR_RED });
    } 

    lines.push(ColorfulText { text: f"Archipelago Randomizer {ARCHIPELAGO_STATE.mod_version}\n\n", color: COLOR_WHITE });

    lines.push(ColorfulText { text: "Not connected to an Archipelago server yet,\nuse the menu to ", color: COLOR_WHITE });
    lines.push(ColorfulText { text: "log in\n\n", color: AP_COLOR_YELLOW });

    if ARCHIPELAGO_DISCONNECTED_INFO_COMPONENT.error_message != "" {
        lines.push(ColorfulText { text: f"{ARCHIPELAGO_DISCONNECTED_INFO_COMPONENT.error_message}\n\n", color: AP_COLOR_GREEN });
    }

    lines.push(ColorfulText { text: "Once logged in, use ", color: COLOR_WHITE });
    lines.push(ColorfulText { text: "Change gamemode ", color: AP_COLOR_YELLOW });
    lines.push(ColorfulText { text: "to switch\nbetween the ", color: COLOR_WHITE });
    lines.push(ColorfulText { text: "main rando ", color: AP_COLOR_YELLOW });
    lines.push(ColorfulText { text: "and the ", color: COLOR_WHITE });
    lines.push(ColorfulText { text: "minigames\n\n", color: AP_COLOR_YELLOW });

    lines.push(ColorfulText { text: "Visit settings to change ", color: COLOR_WHITE });
    lines.push(ColorfulText { text: "UI layout,\n", color: AP_COLOR_YELLOW });
    lines.push(ColorfulText { text: "show the ", color: COLOR_WHITE });
    lines.push(ColorfulText { text: "minimap ", color: AP_COLOR_YELLOW });
    lines.push(ColorfulText { text: "or adjust ", color: COLOR_WHITE });
    lines.push(ColorfulText { text: "logs\n\n", color: AP_COLOR_YELLOW });

    lines.push(ColorfulText { text: "If you have issues with background input,\n", color: COLOR_WHITE });
    lines.push(ColorfulText { text: "hit F1 to ", color: COLOR_WHITE });
    lines.push(ColorfulText { text: "enable/disable movement input", color: AP_COLOR_YELLOW });
    
    let anchor = SETTINGS.archipelago_display_position;
    match anchor {
        Anchor::TopLeft => {
            // Make sure we don't overlap with the menu
            let text_y = match UI_STACK.last() {
                Option::Some(ui) => {
                    let size = Tas::get_text_size("x", SETTINGS.ui_scale);
                    let line_height = size.height;

                    let elements = ui.elements;
                    line_height * (elements.len().to_float() + 1.5)
                },
                Option::None => 0.0,
            };

            ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, 5.0, text_y, anchor, 5.0);
        },
        Anchor::TopCenter    => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, w/2.0, 5.0, anchor, 5.0); },
        Anchor::TopRight     => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, w, 5.0, anchor, 5.0); },
        Anchor::CenterRight  => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, w, h/2.0, anchor, 5.0); },
        Anchor::BottomRight  => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, w, h, anchor, 5.0); },
        Anchor::BottomCenter => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, w/2.0, h, anchor, 5.0); },
        Anchor::BottomLeft   => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, 5.0, h, anchor, 5.0); },
        Anchor::CenterLeft   => { ap_draw_colorful_text(lines, AP_COLOR_GRAY_BG, 5.0, h/2.0, anchor, 5.0); },

        pos => panic(f"unknown/invalid archipelago display position: {pos}"),
    };
}
