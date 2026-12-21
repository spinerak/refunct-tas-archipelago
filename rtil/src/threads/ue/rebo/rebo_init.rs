use std::cell::Cell;
use std::collections::HashMap;
use std::fs::File;
use std::io::Write;
use std::ops::Deref;
use std::path::PathBuf;
use std::time::{Duration, SystemTime, UNIX_EPOCH};
use std::sync::{Arc, MutexGuard};
use archipelago_rs::protocol::{BounceData, ClientMessage, DataStorageOperation, DeathLink, Get, GetDataPackage, ItemsHandlingFlags, NetworkItem, RichMessageColor, RichMessagePart, RichPrint, ServerMessage, Set, SetNotify};
use crossbeam_channel::{Sender, TryRecvError};
use image::Rgba;
use rebo::{DisplayValue, ExecError, IncludeConfig, Map, Output, ReboConfig, Span, Stdlib, VmContext};
use itertools::Itertools;
use once_cell::sync::Lazy;
//use websocket::{ClientBuilder, Message, OwnedMessage, WebSocketError};
use crate::native::{character::USceneComponent, uworld::JUMP6_INDEX, CubeWrapper, PlatformWrapper};
use crate::native::{try_find_element_index, ue::FVector, AActor, ALiftBaseUE, AMyCharacter, AMyHud, ActorWrapper, EBlendMode, FApp, FViewport, KismetSystemLibrary, Level, LevelState, LevelWrapper, ObjectIndex, ObjectWrapper, UGameplayStatics, UMyGameInstance, UObject, UTexture2D, UWorld, UeObjectWrapperType, UeScope, LEVELS};
use crate::threads::{ArchipelagoToRebo, ReboToArchipelago, ReboToStream, StreamToRebo};
use super::{STATE, State};
use serde::{Serialize, Deserialize};
use crate::threads::ue::{Suspend, UeEvent, rebo::YIELDER};
use crate::native::{ElementIndex, ElementType, ue::{FRotator, FLinearColor}, UEngine, TimeOfDay, UWidgetBlueprintLibrary};
use opener;
use chrono::{DateTime, Local};
use crate::threads::ue::iced_ui::Clipboard;
use crate::threads::ue::iced_ui::rebo_elements::{IcedButton, IcedColumn, IcedElement, IcedRow, IcedText, IcedWindow};
use std::cell::RefCell;
use std::ptr;
use std::sync::atomic::{AtomicU64, Ordering};

use crate::native::{BoolValueWrapper, FunctionWrapper, StructValueWrapper};
use crate::native::reflection::DerefToObjectWrapper;
use crate::native::font::replace_unrenderable_chars;
use crate::native::ue::FString;

pub fn create_config(rebo_stream_tx: Sender<ReboToStream>) -> ReboConfig {
    let mut cfg = ReboConfig::new()
        .stdlib(Stdlib::all() - Stdlib::PRINT)
        .interrupt_interval(100)
        .interrupt_function(interrupt_function)
        .diagnostic_output(Output::buffered(move |s| {
            log!("{}", s);
            eprintln!("{}", s);
            rebo_stream_tx.send(ReboToStream::Print(s)).unwrap()
        }))
        .add_function(new_version_string)
        .add_function(print)
        .add_function(step)
        .add_function(step_yield)
        .add_function(load_settings)
        .add_function(store_settings)
        .add_function(list_recordings)
        .add_function(save_recording)
        .add_function(load_recording)
        .add_function(remove_recording)
        .add_function(key_down)
        .add_function(key_up)
        .add_function(move_mouse)
        .add_function(get_last_frame_delta)
        .add_function(get_delta)
        .add_function(set_delta)
        .add_function(get_location)
        .add_function(get_location_and_log)
        .add_function(set_location)
        .add_function(get_rotation)
        .add_function(set_rotation)
        .add_function(get_player_name)
        .add_function(get_steamid)
        .add_function(get_velocity)
        .add_function(set_velocity)
        .add_function(get_acceleration)
        .add_function(set_acceleration)
        .add_function(get_movement_mode)
        .add_function(set_movement_mode)
        .add_function(get_max_fly_speed)
        .add_function(set_max_fly_speed)
        .add_function(get_max_walk_speed)
        .add_function(get_base_speed)
        .add_function(get_max_bonus_speed)
        .add_function(get_level_state)
        .add_function(restart_game)
        .add_function(wait_for_new_game)
        .add_function(draw_line)
        .add_function(draw_text)
        .add_function(draw_rect)
        .add_function(draw_minimap)
        .add_function(set_minimap_alpha)
        .add_function(draw_player_minimap)
        .add_function(player_minimap_size)
        .add_function(set_relocate_image)
        .add_function(minimap_size)
        .add_function(project)
        .add_function(get_viewport_size)
        .add_function(get_text_size)
        .add_function(restart_bounces_rebo)
        .add_function(is_bounce_on)
        .add_function(set_bounce)
        .add_function(set_outro_text_rebo)

        .add_function(spawn_platform_rebo)
        .add_function(spawn_platform_rando_location)
        .add_function(spawn_platform_rando_location_crazy)
        .add_function(spawn_platform_rando_location_2)
        .add_function(spawn_platform_rando_location_3)
        .add_function(spawn_platform_rando_location_4)
        .add_function(spawn_platform_rando_location_5)
        .add_function(spawn_platform_rando_location_uw)
        .add_function(spawn_cube_rando_location)
        .add_function(spawn_cube_rando_location_uw)
        .add_function(add_platform_spawner)
        .add_function(set_platform_location)
        .add_function(set_platform_scale)
        .add_function(start_block_beat_timer)
        .add_function(stop_block_beat_timer)
        .add_function(set_platform_movement_path_rebo)
        .add_function(set_platform_movement_path_min_max_speed_rebo)
        .add_function(destroy_platforms)
        .add_function(destroy_platform_rebo)
        .add_function(destroy_spawners)
        .add_function(disable_collision_randomly)
        .add_function(hide_all_objects)
        .add_function(dehide_objects)
        .add_function(hide_objects)
        .add_function(set_platform_collision)

        .add_function(spawn_cube_rebo)
        .add_function(reset_cubes)
        .add_function(destroy_cubes)
        .add_function(collect_cube)
        .add_function(get_vanilla_cube)
        .add_function(set_cube_collision)
        .add_function(set_cube_color_rebo)
        .add_function(set_cube_color_random)
        .add_function(set_cube_location)
        .add_function(set_cube_rando_location)
        .add_function(set_cube_scale)
        .add_function(get_vanilla_cubes)
        .add_function(get_non_vanilla_cubes)
        .add_function(get_non_vanilla_platforms_rebo)
        .add_function(get_all_cubes)

        .add_function(spawn_pawn)
        .add_function(destroy_pawn)
        .add_function(move_pawn)
        .add_function(set_pawn_velocity)
        .add_function(pawn_location)

        .add_function(set_goal_animation_should_play)
        .add_function(disable_all_buttons)
        .add_function(disable_button_keep_collision)
        .add_function(enable_all_buttons)
        .add_function(enable_button)
        .add_function(enable_all_buttons_no_col_color)

        .add_function(archipelago_connect)
        .add_function(archipelago_disconnect)
        .add_function(archipelago_send_check)
        .add_function(archipelago_goal)
        .add_function(archipelago_ds_get)
        .add_function(archipelago_ds_set_notify)
        .add_function(archipelago_ds_set_add)
        .add_function(archipelago_ds_set_max)
        .add_function(archipelago_ds_push)
        .add_function(get_level)
        .add_function(set_level_rebo)
        .add_function(trigger_element)
        .add_function(trigger_element_by_type_rebo)
        .add_function(activate_buttons_rebo)
        .add_function(deactivate_buttons_rebo)
        .add_function(set_button_enabled_rebo)
        .add_function(trigger_goal_animation)
        .add_function(raise_cluster_rebo)
        .add_function(raise_next_cluster)
        .add_function(get_defunct_rando_sample)
        .add_function(get_rando_sample)

        .add_function(abilities_set_wall_jump)
        .add_function(abilities_set_ledge_grab)
        .add_function(abilities_set_jump_pads)
        .add_function(abilities_set_pipes)
        .add_function(abilities_set_lifts)
        .add_function(abilities_set_swim)
        .add_function(dash)
        .add_function(set_start_seconds)
        .add_function(set_start_partial_seconds)
        .add_function(set_end_seconds)
        .add_function(set_end_partial_seconds)
        .add_function(get_accurate_real_time)
        .add_function(is_windows)
        .add_function(is_linux)
        .add_function(get_clipboard)
        .add_function(set_clipboard)
        .add_function(show_hud)
        .add_function(set_all_cluster_speeds)
        .add_function(list_maps)
        .add_function(load_map)
        .add_function(load_map_included)
        .add_function(save_map)
        .add_function(remove_map)
        .add_function(current_map)
        .add_function(original_map)
        .add_function(get_original_element)
        .add_function(apply_map)
        .add_function(apply_map_cluster_speeds)
        .add_function(apply_map_only_one)
        .add_function(get_looked_at_element_index)
        .add_function(get_all_elements_in_same_cluster)
        .add_function(get_element_bounds)
        .add_function(enable_player_collision)
        .add_function(disable_player_collision)
        .add_function(exit_water)
        .add_function(respawn)        
        .add_function(is_death_link_on)
        .add_function(set_death_link)
        .add_function(open_maps_folder)
        .add_function(open_recordings_folder)
        .add_function(set_lighting_casts_shadows)
        .add_function(set_sky_light_enabled)
        .add_function(set_time_dilation)
        .add_function(set_gravity)
        .add_function(set_camera)
        .add_function(get_time_of_day)
        .add_function(set_time_of_day)
        .add_function(set_sky_time_speed)
        .add_function(set_sky_light_brightness)
        .add_function(set_sky_light_intensity)
        .add_function(set_stars_brightness)
        .add_function(set_fog_enabled)
        .add_function(set_sun_redness)
        .add_function(set_cloud_redness)
        .add_function(set_reflection_render_scale)
        .add_function(set_cloud_speed)
        .add_function(set_outro_time_dilation)
        .add_function(set_outro_dilated_duration)
        .add_function(set_kill_z)
        .add_function(set_gamma)
        .add_function(set_screen_percentage)
        .add_function(set_reticle_width)
        .add_function(set_reticle_height)
        .add_function(get_camera_mode)
        .add_function(set_camera_mode)
        .add_function(set_game_rendering_enabled)
        .add_function(set_input_mode_game_only)
        .add_function(set_input_mode_ui_only)
        .add_function(flush_pressed_keys)
        .add_function(test_stuff)
        .add_function(disable_button)
        .add_external_type(Location)
        .add_external_type(LocationY)
        .add_external_type(Size3D)
        .add_external_type(PlatformBlockBeat)
        .add_external_type(Rotation)
        .add_external_type(Velocity)
        .add_external_type(Acceleration)
        .add_external_type(Vector)
        .add_external_type(TextSize)
        .add_external_type(Line)
        .add_external_type(Color)
        .add_external_type(DrawText)
        .add_external_type(Size)
        .add_external_type(LevelState)
        .add_external_type(Server)
        .add_external_type(Step)
        .add_external_type(Disconnected)
        .add_external_type(RecordFrame)
        .add_external_type(InputEvent)
        .add_external_type(RefunctMap)
        .add_external_type(Cluster)
        .add_external_type(Element)
        .add_external_type(ElementType)
        .add_external_type(ElementIndex)
        .add_external_type(Bounds)
        .add_external_type(TimeOfDay)
        .add_external_type(Segment)
        .add_external_type(IcedWindow)
        .add_external_type(IcedElement)
        .add_external_type(IcedButton)
        .add_external_type(IcedText)
        .add_external_type(IcedRow)
        .add_external_type(IcedColumn)
        .add_external_type(ReboPrintJSONMessage)
        .add_external_type(ReboJSONMessagePart)
        .add_external_type(ReboNetworkItem)
        .add_required_rebo_function(element_pressed)
        .add_required_rebo_function(element_released)
        .add_required_rebo_function(on_key_down)
        .add_required_rebo_function(on_key_up)
        .add_required_rebo_function(on_key_char)
        .add_required_rebo_function(on_mouse_move)
        .add_required_rebo_function(draw_hud)
        .add_required_rebo_function(archipelago_disconnected)
        .add_required_rebo_function(archipelago_received_item)
        .add_required_rebo_function(archipelago_got_grass)
        .add_required_rebo_function(archipelago_checked_location)
        .add_required_rebo_function(archipelago_received_slot_data)
        .add_required_rebo_function(archipelago_received_slot_data_list_of_ints)
        .add_required_rebo_function(archipelago_register_slot)
        .add_required_rebo_function(archipelago_register_player)
        .add_required_rebo_function(archipelago_register_game_item)
        .add_required_rebo_function(archipelago_register_game_location)
        .add_required_rebo_function(archipelago_retrieved)
        .add_required_rebo_function(archipelago_retrieved_list)
        .add_required_rebo_function(archipelago_print_json_message)
        .add_required_rebo_function(archipelago_received_death)
        .add_required_rebo_function(archipelago_received_bounce)
        .add_required_rebo_function(archipelago_tick)
        .add_required_rebo_function(block_brawl_tick)
        .add_required_rebo_function(archipelago_init)
        .add_required_rebo_function(archipelago_set_own_id)
        .add_required_rebo_function(archipelago_setup_datastorage)
        .add_required_rebo_function(ap_log_error)
        .add_required_rebo_function(on_level_state_change)
        .add_required_rebo_function(on_resolution_change)
        .add_required_rebo_function(on_menu_open)
        .add_required_rebo_function(on_wall_jump_input)
    ;
    if let Some(working_dir) = &STATE.lock().unwrap().as_ref().unwrap().working_dir {
        cfg = cfg.include_config(IncludeConfig::InDirectory(PathBuf::from(working_dir)));
    }
    cfg
}

#[derive(rebo::ExternalType)]
pub enum Step {
    Tick,
    NewGame,
    Yield,
}

#[derive(rebo::ExternalType)]
pub enum Disconnected {
    Closed,
    ManualDisconnect,
    SendFailed,
    ReceiveFailed,
    ConnectionRefused,
    LocalTimeOffsetTooManyTries,
    RoomNameTooLong,
}

#[derive(rebo::ExternalType)]
pub struct Segment {
    pub name: String,
    pub time: f64,
    pub pb_time: f64,
    pub best_time: f64,
}

#[derive(rebo::ExternalType, Debug, Serialize, Deserialize)]
pub struct ReboPrintJSONMessage {
    pub _type: String, // the JSONMessage type field is optional, but we'll enforce it
    pub data: Vec<ReboJSONMessagePart>,

    // For certain message types, we'll also include this information, so that we can filter correctly
    pub receiving: Option<isize>,
    pub item: Option<ReboNetworkItem>,
}

#[derive(rebo::ExternalType, Debug, Serialize, Deserialize)]
pub struct ReboJSONMessagePart {
    pub _type: String, // the JSONMessagePart type field is optional, but we'll enforce it
    pub text: Option<String>,
    pub color: Option<String>,
    pub flags: Option<usize>,
    pub player: Option<isize>,
}

#[derive(rebo::ExternalType, Debug, Serialize, Deserialize)]
pub struct ReboNetworkItem {
    pub item: isize,
    pub location: isize,
    pub player: isize,
    pub flags: isize,
}

impl ReboPrintJSONMessage {
    pub fn from(print_json: &RichPrint) -> ReboPrintJSONMessage {
        let _type: String;
        let _data: &Vec<RichMessagePart>;

        let (_type, _data) = match print_json {
            RichPrint::ItemSend { data, .. } => (String::from("ItemSend"), data),
            RichPrint::ItemCheat { data, .. } => (String::from("ItemCheat"), data),
            RichPrint::Hint { data, .. } => (String::from("Hint"), data),
            RichPrint::Join { data, .. } => (String::from("Join"), data),
            RichPrint::Part { data, .. } => (String::from("Part"), data),
            RichPrint::Chat { data, .. } => (String::from("Chat"), data),
            RichPrint::ServerChat { data, .. } => (String::from("ServerChat"), data),
            RichPrint::Tutorial { data, .. } => (String::from("Tutorial"), data),
            RichPrint::TagsChanged { data, .. } => (String::from("TagsChanged"), data),
            RichPrint::CommandResult { data, .. } => (String::from("CommandResult"), data),
            RichPrint::AdminCommandResult { data, .. } => (String::from("AdminCommandResult"), data),
            RichPrint::Goal { data, .. } => (String::from("Goal"), data),
            RichPrint::Release { data, .. } => (String::from("Release"), data),
            RichPrint::Collect { data, .. } => (String::from("Collect"), data),
            RichPrint::Countdown { data, .. } => (String::from("Countdown"), data),
            RichPrint::Unknown { data, .. } => (String::from("Text"), data),
        };

        let (_receiving, _item) = match print_json {
            RichPrint::ItemSend { receiving, item, .. }
            | RichPrint::ItemCheat { receiving, item, .. }
            | RichPrint::Hint { receiving, item, .. } => {
                    (Some(*receiving as isize), Some(ReboNetworkItem::from(item)))
            },
            _ => (None, None),
        };

        ReboPrintJSONMessage {
            _type: _type,
            data: _data.iter().map(ReboJSONMessagePart::from).collect(),
            receiving: _receiving,
            item: _item,
        }
    }
}

impl ReboJSONMessagePart {
    pub fn from(json_message_part: &RichMessagePart) -> ReboJSONMessagePart {
        match json_message_part {
            RichMessagePart::PlayerId { id, .. } => ReboJSONMessagePart {
                _type: String::from("player_id"),
                text: Some(id.to_string()),
                color: None, flags: None, player: None,
            },
            RichMessagePart::PlayerName { text, .. } => ReboJSONMessagePart {
                _type: String::from("player_name"),
                text: Some(String::from(text)),
                color: None, flags: None, player: None,
            },
            RichMessagePart::ItemId { id, flags, player, .. } => ReboJSONMessagePart {
                _type: String::from("item_id"),
                text: Some(id.to_string()),
                flags: Some(Into::<u8>::into(flags.clone()) as usize),
                player: Some(*player as isize),
                color: None,
            },
            RichMessagePart::ItemName { text, flags, player, .. } => ReboJSONMessagePart {
                _type: String::from("item_name"),
                text: Some(String::from(text)),
                flags: Some(Into::<u8>::into(flags.clone()) as usize),
                player: Some(*player as isize),
                color: None,
            },
            RichMessagePart::LocationId { id, player, .. } => ReboJSONMessagePart {
                _type: String::from("location_id"),
                text: Some(id.to_string()),
                player: Some(*player as isize),
                color: None, flags: None,
            },
            RichMessagePart::LocationName { text, player, .. } => ReboJSONMessagePart {
                _type: String::from("location_name"),
                text: Some(String::from(text)),
                player: Some(*player as isize),
                color: None, flags: None,
            },
            RichMessagePart::EntranceName { text, .. } => ReboJSONMessagePart {
                _type: String::from("entrance_name"),
                text: Some(String::from(text)),
                color: None, flags: None, player: None,
            },
            RichMessagePart::Color { text, color, .. } => ReboJSONMessagePart {
                _type: String::from("color"),
                text: Some(String::from(text)),
                color: Some(json_color_to_string(color)),
                flags: None, player: None,
            },
            RichMessagePart::Text { text, .. } => ReboJSONMessagePart {
                _type: String::from("text"),
                text: Some(String::from(text)),
                color: None, flags: None, player: None,
            },
        }
    }
}

impl ReboNetworkItem {
    pub fn from(item: &NetworkItem) -> ReboNetworkItem {
        ReboNetworkItem {
            item: item.item as isize,
            location: item.location as isize,
            player: item.player as isize,
            flags: Into::<u8>::into(item.flags.clone()) as isize,
        }
    }
}

fn json_color_to_string(json_color: &RichMessageColor) -> String {
    match json_color {
        RichMessageColor::Bold => "bold",
        RichMessageColor::Underline => "underline",
        RichMessageColor::Black => "black",
        RichMessageColor::Red => "red",
        RichMessageColor::Green => "green",
        RichMessageColor::Yellow => "yellow",
        RichMessageColor::Blue => "blue",
        RichMessageColor::Magenta => "magenta",
        RichMessageColor::Cyan => "cyan",
        RichMessageColor::White => "white",
        RichMessageColor::BlackBg => "black_bg",
        RichMessageColor::RedBg => "red_bg",
        RichMessageColor::GreenBg => "green_bg",
        RichMessageColor::YellowBg => "yellow_bg",
        RichMessageColor::BlueBg => "blue_bg",
        RichMessageColor::MagentaBg => "magenta_bg",
        RichMessageColor::CyanBg => "cyan_bg",
        RichMessageColor::WhiteBg => "white_bg",
    }.to_string()
}

/// Check internal state and channels to see if we should stop.
fn interrupt_function<'i>(_vm: &mut VmContext<'i, '_, '_>) -> Result<(), ExecError<'i>> {
    loop {
        let result = STATE.lock().unwrap().as_ref().unwrap().stream_rebo_rx.try_recv();
        match result {
            Ok(res) => match res {
                StreamToRebo::WorkingDir(_) => {
                    log!("Got WorkingDir, but can't set it during execution");
                    panic!()
                }
                StreamToRebo::Start(_, _) => {
                    log!("Got StreamToRebo::Start but rebo is already running");
                    panic!()
                }
                StreamToRebo::Stop => {
                    log!("Should Exit");
                    return Err(ExecError::Panic);
                }
            }
            Err(TryRecvError::Empty) => return Ok(()),
            Err(e) => {
                log!("Error stream_rebo_rx.try_recv: {:?}", e);
                panic!();
            }
        }
    }
}

#[rebo::function("Tas::test_stuff")]
fn test_stuff() {
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        let first_button = scope.get(levels[0].buttons[0]);
        first_button.set_beacon_color(0.0, 1.0, 1.0);
        first_button.set_pressed(!first_button.is_pressed());
        first_button.set_collision(!first_button.is_pressed());
    });
}

#[rebo::function("Tas::disable_button")]
fn disable_button(level_index: usize, button_index: usize) {
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        let button = scope.get(levels[level_index].buttons[button_index]);
        button.set_pressed(true);
        button.set_collision(false);
    });
}

#[rebo::function("Tas::disable_button_keep_collision")]
fn disable_button_keep_collision(level_index: usize, button_index: usize) {
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        let button = scope.get(levels[level_index].buttons[button_index]);
        button.set_pressed(true);
    });
}

#[rebo::function("Tas::disable_all_buttons")]
fn disable_all_buttons() {
    let levels = LEVELS.lock().unwrap();
    UeScope::with(|scope| {
        for level in levels.iter() {
            for button_index in level.buttons.iter() {
                let button = scope.get(*button_index);
                button.set_pressed(true);
                button.set_collision(false);
            }
        }
    });
}

#[rebo::function("Tas::enable_button")]
fn enable_button(level_index: usize, button_index: usize, color: Color) {
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        let button = scope.get(levels[level_index].buttons[button_index]);
        button.set_pressed(false);
        button.set_collision(true);
        button.set_beacon_color(color.red, color.green, color.blue);
    });
}

#[rebo::function("Tas::enable_all_buttons")]
fn enable_all_buttons() {
    let levels = LEVELS.lock().unwrap();
    UeScope::with(|scope| {
        for (level_index, level) in levels.iter().enumerate() {
            for button_index in level.buttons.iter() {
                let button = scope.get(*button_index);
                button.set_pressed(false);
                button.set_collision(true);
                if level_index == 30 { //yellow
                    button.set_beacon_color(1.0, 1.0, 0.0);
                }else {
                    button.set_beacon_color(1.0, 0.0, 0.0);
                }
            }
        }
    });
}

#[rebo::function("Tas::enable_all_buttons_no_col_color")]
fn enable_all_buttons_no_col_color(color: Color) {
    let levels = LEVELS.lock().unwrap();
    UeScope::with(|scope| {
        for level in levels.iter() {
            for button_index in level.buttons.iter() {
                let button = scope.get(*button_index);
                button.set_pressed(false);
                button.set_collision(false);
                button.set_beacon_color(color.red, color.green, color.blue);
            }
        }
    });
}

#[rebo::function("Tas::set_goal_animation_should_play")]
fn set_goal_animation_should_play(enabled: bool) {
    // Enables/disables the endgame animation that is triggered by the final button
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        let final_button = scope.get(&levels[levels.len()-1].buttons[0]);
        let mut button_pressed_delegate = final_button.get_field("ButtonPressed").as_multicast_delegate().unwrap();
        unsafe { button_pressed_delegate._set_invocation_list_len(if enabled { 2 } else { 0 }) };
    });
}

#[rebo::function(raw("Tas::new_version_string"))]
fn new_version_string() -> Option<String> {
    STATE.lock().unwrap().as_ref().unwrap().new_version_string.clone()
}

#[rebo::function(raw("print"))]
fn print(..: _) {
    let joined = args.as_slice().iter().map(DisplayValue).join(", ");
    log!("{}", joined);
    STATE.lock().unwrap().as_ref().unwrap().rebo_stream_tx.send(ReboToStream::Print(joined)).unwrap();
}

#[rebo::function(raw("Tas::step"))]
fn step() -> Step {
    step_internal(vm, expr_span, Suspend::Return)?
}
#[rebo::function(raw("Tas::yield_"))]
fn step_yield() -> Step {
    step_internal(vm, expr_span, Suspend::Yield)?
}
fn request_next_datapackage(mut state: MutexGuard<'_, Option<State>>) {
    if let Some(game) = state.as_mut().unwrap().missing_datapackages.pop() {
        let tx = &state.as_ref().unwrap().rebo_archipelago_tx;
        tx.send(ReboToArchipelago::ClientMessage(
            ClientMessage::GetDataPackage(GetDataPackage { games: Some(vec![game.clone()]) })
        )).unwrap();
    }
}
fn step_internal<'i>(vm: &mut VmContext<'i, '_, '_>, expr_span: Span, suspend: Suspend) -> Result<Step, ExecError<'i>> {
    // get level state before and after we advance the UE frame to see changes created by Refunct itself
    let old_level_state = LevelState::get();

    if let Some(delta) = STATE.lock().unwrap().as_ref().unwrap().delta {
        FApp::set_delta(delta);
    }

    loop {
        let mut to_be_returned = None;
        // yield back to UE stack, but not necessarily the UE loop
        let evt = YIELDER.with(|yielder| unsafe { (*yielder.get()).suspend(suspend) });
        match evt {
            UeEvent::Tick => to_be_returned = Some(Step::Tick),
            UeEvent::ElementPressed(index) => {
                if index.element_type == ElementType::Cube && index.cluster_index == 9999 {
                    maybe_remove_extra_cube(index.element_index as i32);
                }
                // log!("Element pressed {:?}", index);
                element_pressed(vm, index)?
            },
            UeEvent::ElementReleased(index) => element_released(vm, index)?,
            UeEvent::NothingHappened => to_be_returned = Some(Step::Yield),
            UeEvent::NewGame => to_be_returned = Some(Step::NewGame),
            UeEvent::KeyDown(key, repeat) => {
                let key = STATE.lock().unwrap().as_mut().unwrap().ui.key_pressed(key);
                on_key_down(vm, key.raw_key_code, key.raw_character_code, repeat)?
            },
            UeEvent::KeyUp(key, repeat) => {
                let key = STATE.lock().unwrap().as_mut().unwrap().ui.key_released(key);
                on_key_up(vm, key.raw_key_code, key.raw_character_code, repeat)?
            },
            UeEvent::KeyChar(character, repeat) => on_key_char(vm, character.to_string(), repeat)?,
            UeEvent::MouseMove(x, y) => {
                let (absx, absy) = AMyCharacter::get_mouse_position();
                STATE.lock().unwrap().as_mut().unwrap().ui.mouse_moved(absx as u32, absy as u32);
                on_mouse_move(vm, x, y)?
            },
            UeEvent::MouseButtonDown(button) => {
                STATE.lock().unwrap().as_mut().unwrap().ui.mouse_button_pressed(button.to_iced_button());
            },
            UeEvent::MouseButtonUp(button) => {
                STATE.lock().unwrap().as_mut().unwrap().ui.mouse_button_released(button.to_iced_button());
            },
            UeEvent::MouseWheel(delta) => {
                STATE.lock().unwrap().as_mut().unwrap().ui.mouse_wheel(delta);
            },
            UeEvent::DrawHud => {
                // handle events
                loop {
                    let Some(function) = STATE.lock().unwrap().as_mut().unwrap().ui.next_ui_event() else { break };
                    vm.call_bound_function(function, expr_span)?;
                }

                // draw old UI
                draw_hud(vm)?
            },
            UeEvent::ApplyResolutionSettings => {
                let (width, height) = AMyCharacter::get_player().get_viewport_size();
                STATE.lock().unwrap().as_mut().unwrap().ui.resize(width.try_into().unwrap(), height.try_into().unwrap());
                on_resolution_change(vm)?
            },
            UeEvent::AddToScreen => on_menu_open(vm)?,
            UeEvent::WallJumpInput => on_wall_jump_input(vm)?,
        }

        // check archipelago
        loop {
            let res = STATE.lock().unwrap().as_mut().unwrap().archipelago_rebo_rx.try_recv();
            match res {
                Err(TryRecvError::Empty) => break,
                Err(TryRecvError::Disconnected) => panic!("archipelago_rebo_rx became disconnected"),
                Ok(ArchipelagoToRebo::ConnectionFailed(cause)) => {
                    ap_log_error(vm, "Failed connecting to archipelago server:".to_string())?;
                    for line in cause.split("\n") {
                        ap_log_error(vm, format!(" - {}", line.trim().to_string()))?;
                    }
                    archipelago_disconnected(vm, "".to_string())?
                },
                Ok(ArchipelagoToRebo::ConnectionAborted) => {
                    log!("ArchipelagoToRebo::ConnectionAborted");
                    archipelago_disconnected(vm, "".to_string())?
                    
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::RoomInfo(info))) => {
                    log!("RoomInfo message");
                    let msg = format!("Archipelago ServerMessage::RoomInfo: {:?}", info);
                    log!("{}", msg);
                    
                    let mut state = STATE.lock().unwrap();
                    let tx = &state.as_ref().unwrap().rebo_archipelago_tx;
                    for game in &info.games {
                        tx.send(ReboToArchipelago::ClientMessage(
                            ClientMessage::GetDataPackage(GetDataPackage { games: Some(vec![game.clone()]) })
                        )).unwrap();
                    }

                    state.as_mut().unwrap().missing_datapackages = info.games.clone();
                    request_next_datapackage(state);
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::ConnectionRefused(info))) => {
                    log!("ConnectionRefused message");
                    let msg = format!("Archipelago ServerMessage::ConnectionRefused: {:?}", info);
                    log!("{}", msg);
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::Connected(info))) => {
                    log!("Connected message");
                    let msg = format!("Archipelago ServerMessage::Connected: {:?}", info);
                    log!("{}", msg);
                    // example of message:
                    // Connected { 
                    //    team: 0, 
                    //    slot: 1, 
                    //    players: [NetworkPlayer { team: 0, slot: 1, alias: "Player1", name: "Player1" }], 
                    //    missing_locations: [10010103, 10010104], 
                    //    checked_locations: [10010102, 10010105], 
                    //    slot_data: Object {"ap_world_version": String("0.1.0"), "goal": Number(3)}, 
                    //    slot_info: {1: NetworkSlot { name: "Player1", game: "Refunct", type: Player, group_members: [] }}, 
                    //    hint_points: 2 
                    // }
                    archipelago_init(vm, 0 as usize)?;

                    archipelago_set_own_id(vm, info.team as isize, info.slot as isize)?;

                    STATE.lock().unwrap().as_mut().unwrap().slot = info.slot;

                    for loc in &info.checked_locations {
                        let value: i64 = *loc;
                        archipelago_checked_location(vm,
                            value as usize,
                        )?;
                    }

                    for (key, value) in info.slot_data.as_object().unwrap() {
                        if value.is_array() {
                            let array = value.as_array().unwrap();

                            if array.first().is_some_and(|v| v.is_array()) {
                                // Vec<Vec<i64>>
                                for (i, inner) in array.iter().enumerate() {
                                    archipelago_received_slot_data_list_of_ints(
                                        vm,
                                        format!("{}__{}", key, i),
                                        inner.as_array().unwrap()
                                            .iter()
                                            .map(|v| v.as_i64().unwrap())
                                            .collect::<Vec<i64>>()
                                    )?;
                                }
                            } else {
                                if array.first().is_some_and(|v| v.is_i64()) {
                                    // Vec<i64>
                                    log!("Received slot data list for key {}: {:?}", key, array);
                                    archipelago_received_slot_data_list_of_ints(
                                        vm,
                                        key.clone(),
                                        array.iter()
                                            .map(|v| v.as_i64().unwrap())
                                            .collect::<Vec<i64>>()
                                    )?;
                                } else {
                                    // Vec<String>
                                    // not necessary currently and also doesn't work quite yet
                                    // archipelago_received_slot_data_list_of_strs(
                                    //     vm,
                                    //     key.clone(),
                                    //     array.iter()
                                    //         .map(|v| v.as_str().unwrap().to_string())
                                    //         .collect::<Vec<String>>()
                                    // )?;
                                }
                            }
                        } else {
                            archipelago_received_slot_data(
                                vm,
                                key.clone(),
                                value.clone().to_string()
                            )?;
                        }
                    }

                    for (key, value) in info.slot_info {
                        archipelago_register_slot(vm,
                            key as isize,
                            value.name.clone(),
                            value.game.clone(),
                            value.r#type as usize,
                            value.group_members.into_iter().map(|x| x as isize).collect()
                        )?;
                    }

                    for player in info.players {
                        archipelago_register_player(vm,
                            player.team as isize,
                            player.slot as isize,
                            player.alias.clone(),
                            player.name.clone()
                        )?;
                    }

                    archipelago_setup_datastorage(vm)?;
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::ReceivedItems(received))) => {
                    log!("ReceivedItems message");
                    let msg = format!("Archipelago ServerMessage::ReceivedItems: {:?}", received);
                    log!("{}", msg);

                    let mut index = received.index;
                    //loop through received items
                    for net in &received.items {
                        let id = net.item as i32;
                        //log!("APAPAP Received Item: {}", id);

                        archipelago_received_item(vm, index as usize, id as usize, received.index as usize)?;

                        index += 1;
                    }
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::LocationInfo(info))) => {
                    log!("LocationInfo message");
                    let msg = format!("Archipelago ServerMessage::LocationInfo: {:?}", info);
                    log!("{}", msg);
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::RoomUpdate(info))) => {
                    log!("RoomUpdate message");
                    let msg = format!("Archipelago ServerMessage::RoomUpdate: {:?}", info);
                    log!("{}", msg);
                    // example output: Archipelago ServerMessage::RoomUpdate: RoomUpdate { version: None, tags: None, password_required: false, permissions: None, hint_cost: None, location_check_points: None, games: None, datapackage_versions: None, datapackage_checksums: None, seed_name: None, time: None, hint_points: Some(3), players: None, checked_locations: Some([10010104]), missing_locations: None }
                    for loc in info.checked_locations.unwrap_or_default() {
                        let value: i64 = loc;
                        archipelago_checked_location(vm, value as usize)?;
                    }
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::Print(text))) => {
                    log!("Print message");
                    let msg = format!("Archipelago ServerMessage::Print: {:?}", text);
                    log!("{}", msg);
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::RichPrint(json))) => {
                    log!("PrintJSON message");
                    let msg = format!("Archipelago ServerMessage::PrintJSON: {:?}", json);
                    log!("{}", msg);

                    archipelago_print_json_message(vm, ReboPrintJSONMessage::from(&json))?;
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::DataPackage(pkg))) => {
                    // log!("DataPackage message");
                    // let msg = format!("Archipelago ServerMessage::DataPackage: {:?}", pkg);
                    // log!("{}", msg);

                    for (game_name, game_data) in pkg.data.games {
                        for (item_name, item_id) in game_data.item_name_to_id {
                            archipelago_register_game_item(vm, game_name.clone(), Arc::unwrap_or_clone(item_name), item_id.to_string())?;
                        }
                        for (location_name, location_id) in game_data.location_name_to_id {
                            archipelago_register_game_location(vm, game_name.clone(), Arc::unwrap_or_clone(location_name), location_id.to_string())?;
                        }
                    }

                    let state = STATE.lock().unwrap();
                    request_next_datapackage(state);
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::Bounced(info))) => {
                    log!("Bounced message");
                    let msg = format!("Archipelago ServerMessage::Bounced: {:?}", info);
                    log!("{}", msg);
                    match info.data {
                        BounceData::DeathLink(DeathLink { source, cause, .. }) => {
                            log!("[{}] {:?}", source, cause);
                            AMyCharacter::respawn();
                            archipelago_received_death(vm, source, cause.unwrap_or(String::from("")))?;
                        }
                        // example: Generic bounce data: Some(Array [String("player1"), Number(10), Number(20), Number(30)])
                        // can only be bounce location for now
                        
                        
                        BounceData::Generic(data) => {
                            if let Some(data) = data {
                                if let Some(array) = data.as_array() {
                                    let btype = array.get(0).and_then(|v| v.as_str()).unwrap_or("");
                                    if btype == "RefMvm" {
                                        if STATE.lock().unwrap().as_ref().unwrap().bounce_active > 0 {
                                            let slot = array.get(1).and_then(|v| v.as_i64()).unwrap_or(-100);
                                            let playername = array.get(2).and_then(|v| v.as_str()).unwrap_or("");
                                            let milliseconds = array.get(3).and_then(|v| v.as_i64()).unwrap_or(-100);

                                            if slot != -100 && playername != "" && milliseconds != -100 {

                                                let parse_i64_list = |value: Option<&serde_json::Value>| -> Vec<i64> {
                                                    match value {
                                                        Some(v) => {
                                                            if let Some(arr) = v.as_array() {
                                                                arr.iter().map(|val| val.as_i64().unwrap_or(0)).collect()
                                                            } else {
                                                                v.as_i64().map(|n| vec![n]).unwrap_or_default()
                                                            }
                                                        }
                                                        None => Vec::new(),
                                                    }
                                                };

                                                let xs = parse_i64_list(array.get(4));
                                                let ys = parse_i64_list(array.get(5));
                                                let zs = parse_i64_list(array.get(6));
                                                // log!("Generic bounce data: type={}, playername={}, xs={:?}, ys={:?}, zs={:?}", btype, playername, xs, ys, zs);
                                                
                                                if xs.len() > 0 && xs.len() == ys.len() && xs.len() == zs.len() {
                                                    
                                                    let bounce_location_id = {
                                                        let state = STATE.lock().unwrap();
                                                        state.as_ref().unwrap().bounce_location_id.clone()
                                                    };
                                                    {
                                                        let mut state = STATE.lock().unwrap();
                                                        let state = state.as_mut().unwrap();
                                                        if !state.slots_in_action.contains(&slot) && state.slots_in_action.len() < state.bounce_active {
                                                            state.slots_in_action.push(slot);
                                                        }
                                                        if !state.slots_in_action_new.contains(&slot) && state.slots_in_action_new.len() < state.bounce_active {
                                                            state.slots_in_action_new.push(slot);
                                                        }
                                                    }

                                                    if Some(playername.to_string()) != bounce_location_id {
                                                        {
                                                            let mut state = STATE.lock().unwrap();
                                                            let state = state.as_mut().unwrap();
                                                            state.last_bounce_update_time_others = std::time::Instant::now();
                                                            state.bounces_received_since_last_send += 1;
                                                        }
                                                        let timenow = std::time::SystemTime::now().duration_since(std::time::UNIX_EPOCH).unwrap().as_millis() as i64;
                                                        // log!("Generic bounce data is a RefMvm bounce and the playername does not match the this bounce_location_id: {:?} != {:?}", Some(playername.to_string()), bounce_location_id);
                                                        archipelago_received_bounce(vm, slot, String::from(playername), timenow, milliseconds, xs, ys, zs)?;
                                                    }
                                                }else{
                                                    log!("Generic bounce data is a RefMvm bounce but the xs, ys, zs arrays are not the same length or empty: xs={:?}, ys={:?}, zs={:?}", xs, ys, zs);
                                                }
                                            }else{
                                                log!("Generic bounce data is a RefMvm bounce but missing slot, playername or milliseconds: slot={}, playername={}, milliseconds={}", slot, playername, milliseconds);
                                            }
                                        }
                                    } else {
                                        log!("Something else than refunct movement: {:?}", btype);
                                    }
                                } else {
                                    log!("Not an array?!");
                                }
                            }
                        }
                    }
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::InvalidPacket(pkt))) => {
                    log!("InvalidPacket message");
                    let msg = format!("Archipelago ServerMessage::InvalidPacket: {:?}", pkt);
                    log!("{}", msg);
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::Retrieved(info))) => {
                    log!("Retrieved message");
                    let msg = format!("Archipelago ServerMessage::Retrieved: {:?}", info);
                    log!("{}", msg);
                    for (key, value) in info.keys.as_object().unwrap() {
                        if value.is_null() {
                            continue;
                        }
                        if value.is_array() {
                            match serde_json::from_value(value.clone()) {
                                Ok(list) => archipelago_retrieved_list(vm, key.clone(), list)?,
                                Err(e) => log!("Failed to deserialize archipelago key {} list: {}", key, e),
                            }
                        } else {
                            match serde_json::to_string(value) {
                                Ok(s) => archipelago_retrieved(vm, key.clone(), s)?,
                                Err(e) => log!("Failed to serialize archipelago key {} value: {}", key, e),
                            }
                        }
                    }
                },
                Ok(ArchipelagoToRebo::ServerMessage(ServerMessage::SetReply(reply))) => {
                    // example: SetReply { key: "RFBB_r_0_1", value: Number(17), original_value: Some(Number(16)) }
                    log!("SetReply message");
                    let msg = format!("Archipelago ServerMessage::SetReply: {:?}", reply);
                    log!("{}", msg);
                    let key = reply.key;
                    let value = reply.value;
                    if value.is_array() {
                        match serde_json::from_value(value.clone()) {
                            Ok(list) => archipelago_retrieved_list(vm, key.clone(), list)?,
                            Err(e) => log!("Failed to deserialize archipelago key {} list: {}", key, e),
                        }
                    } else {
                        archipelago_retrieved(vm, key.clone(), value.to_string())?;
                    }
                },
            }
        }

        // get current timestamp in milliseconds:
        let before = std::time::SystemTime::now().duration_since(std::time::UNIX_EPOCH).unwrap().as_millis() as u64;
        
        let _ = archipelago_tick(vm, before)?;
        let _ = block_brawl_tick(vm, before)?;
        
        tick();

        match to_be_returned {
            Some(ret) => {
                // call level-state event function
                let new_level_state = LevelState::get();
                if old_level_state != new_level_state {
                    on_level_state_change(vm, old_level_state.clone(), new_level_state)?;
                }
                return Ok(ret)
            },
            None => (),
        }
    }
}
thread_local! {
    static LAST_TICK_FRAME: Cell<u64> = Cell::new(0);
}
static LAST_PROCESSED_DELTA_BITS: AtomicU64 = AtomicU64::new(0);


struct CachedPlatform {
    platform_id: i32,
    size: Size3D,
    // platform_ptr: *mut UObject,
    root_component_ptr: *mut UObject,
    set_location_func_ptr: *mut UObject,
    set_size_func_ptr: *mut UObject,
    movement: Option<PlatformMovement>,
}

impl CachedPlatform {
    pub fn set_location_and_rotation_cached(
        &self,
        x: f32,
        y: f32,
        z: f32,
        pitch_deg: f32,
        yaw_deg: f32,
        roll_deg: f32,
        sx: f32,
        sy: f32, 
        sz: f32,
    ) {

        unsafe {
            if let Some(func) =
                ObjectWrapper::new(self.set_location_func_ptr).try_upcast::<FunctionWrapper>()
            {
                let half_x = sx * 125.;
                let half_y = sy * 125.;
                let half_z = sz * 125.;

                // Pivot is one corner, cube extends in +X +Y +Z
                let mut ox = half_x;
                let mut oy = half_y;
                let mut oz = half_z;

                if pitch_deg != 0.0 || yaw_deg != 0.0 || roll_deg != 0.0 {

                    let pitch = -pitch_deg.to_radians();
                    let yaw   = yaw_deg.to_radians();
                    let roll  = -roll_deg.to_radians();

                    // ---- 1. Roll (X axis) ----
                    {
                        let cos_r = roll.cos();
                        let sin_r = roll.sin();

                        let ny = oy * cos_r - oz * sin_r;
                        let nz = oy * sin_r + oz * cos_r;

                        oy = ny;
                        oz = nz;
                    }

                    // ---- 2. Pitch (Y axis) ----
                    {
                        let cos_p = pitch.cos();
                        let sin_p = pitch.sin();

                        let nx = ox * cos_p + oz * sin_p;
                        let nz = -ox * sin_p + oz * cos_p;

                        ox = nx;
                        oz = nz;
                    }

                    // ---- 3. Yaw (Z axis) ----
                    {
                        let cos_y = yaw.cos();
                        let sin_y = yaw.sin();

                        let nx = ox * cos_y - oy * sin_y;
                        let ny = ox * sin_y + oy * cos_y;

                        ox = nx;
                        oy = ny;
                    }
                }

                let final_x = x - ox;
                let final_y = y - oy;
                let final_z = z - oz;

                let params = func.create_argument_struct();

                let location: StructValueWrapper =
                    params.get_field("NewLocation").unwrap();
                location.get_field("X").unwrap::<&Cell<f32>>().set(final_x);
                location.get_field("Y").unwrap::<&Cell<f32>>().set(final_y);
                location.get_field("Z").unwrap::<&Cell<f32>>().set(final_z);

                let rotation: StructValueWrapper =
                    params.get_field("NewRotation").unwrap();
                rotation.get_field("Pitch").unwrap::<&Cell<f32>>().set(pitch_deg);
                rotation.get_field("Yaw").unwrap::<&Cell<f32>>().set(yaw_deg);
                rotation.get_field("Roll").unwrap::<&Cell<f32>>().set(roll_deg);

                params.get_field("bSweep")
                    .unwrap::<BoolValueWrapper>()
                    .set(false);

                params.get_field("bTeleport")
                    .unwrap::<BoolValueWrapper>()
                    .set(true);

                func.call(self.root_component_ptr, &params);
            }
        }
    }

    pub fn set_size_cached(&self, x: f32, y: f32, z: f32) {
        unsafe {
            // let object = ObjectWrapper::new(self.root_component_ptr);
            if let Some(func) = ObjectWrapper::new(self.set_size_func_ptr).try_upcast::<FunctionWrapper>() {
                let params = func.create_argument_struct();
                let location: StructValueWrapper = params.get_field("NewScale3D").unwrap();
                location.get_field("X").unwrap::<&Cell<f32>>().set(x);
                location.get_field("Y").unwrap::<&Cell<f32>>().set(y);
                location.get_field("Z").unwrap::<&Cell<f32>>().set(z);
                func.call(self.root_component_ptr, &params);
            }
        }
    }
}

struct PlatformSpawner {
    speed: f32,
    locations: Vec<Vec<f32>>,
    size: Size3D,  // size of the spawned platform
    rotation: Rotation,  // rotation of the spawned platform
    rotation_delta: Rotation,  // rotation delta of the spawned platform
    end_behavior: u8,
    interval: f32,  // constant time between spawns
    timer: f32,     // countdown timer
}

impl PlatformSpawner {
    pub fn tick(&mut self, delta: f32) {
        self.timer -= delta;

        if self.timer <= 0.0 {
            // log!("Spawning platform at location: {:?}, rotation: {:?}", self.locations[0], self.rotation);
            let loc = Location { x: self.locations[0][0], y: self.locations[0][1], z: self.locations[0][2] };
            let rot = self.rotation;
            set_platform_movement_path(
                spawn_platform(
                    loc,
                    rot,
                    self.size
                ), 
                self.speed, self.locations.clone(), loc, rot, self.size, self.rotation_delta, self.end_behavior
            );
            
            self.timer = self.interval;
        }
    }
}

#[rebo::function("Tas::restart_bounces")]
fn restart_bounces_rebo(seconds: f32) {
    restart_bounces(seconds);
}

fn restart_bounces(seconds: f32) {
    log!("Start restart bounces");
    let mut state = STATE.lock().unwrap();
    let state = state.as_mut().unwrap();
    state.bounce_locations_xs.clear();
    state.bounce_locations_ys.clear();
    state.bounce_locations_zs.clear();
    let offset = std::time::Duration::from_secs_f32(seconds);
    state.last_bounce_update_time_others = std::time::Instant::now() + offset;
    state.last_bounce_refresh_slots = std::time::Instant::now() + offset;
    state.slots_in_action.clear();
    state.slots_in_action_new.clear();
    state.full_bounce_next = true;
    log!("End restart bounces");
}

#[rebo::function("Tas::set_bounce")]
fn set_bounce(st: usize) {
    {
        log!("Setting bounce");
        let mut state = STATE.lock().unwrap();
        let state = state.as_mut().unwrap();
        state.bounce_active = st;
        log!("Set bounce to {:?}", state.bounce_active);
    }
    // if st > 0 {
    //     restart_bounces();
    // }
}
#[rebo::function("Tas::is_bounce_on")]
fn is_bounce_on() -> usize {
    log!("Is bounce on?");
    let mut state = STATE.lock().unwrap();
    let state = state.as_mut().unwrap();
    log!("Is bounce on? {:?}", state.bounce_active);
    return state.bounce_active;
}

pub fn tick(){
    let delta = FApp::delta();
    let bits = delta.to_bits();

    let last = LAST_PROCESSED_DELTA_BITS.load(Ordering::Relaxed);
    if last == bits {
        // Already ticked this frame
        return;
    }

    if STATE.lock().unwrap().as_ref().unwrap().bounce_active > 0 {
        bounce_location();
    }
    
    if AMyCharacter::get_player().movement_mode() == 1 {
        let mut state = STATE.lock().unwrap();
        let state = state.as_mut().unwrap();
        state.dashes_left = 2;
    }

    LAST_PROCESSED_DELTA_BITS.store(bits, Ordering::Relaxed);
    
    let (x, y, z) = AMyCharacter::get_player().location();
    let (rx, ry, rz) = AMyCharacter::get_player().rotation();
    
    tick_platforms_once_per_frame(delta);
    tick_platform_spawners_once_per_frame(delta);

    if STATE.lock().unwrap().as_ref().unwrap().block_beat_enabled {
        block_beat_tick(delta);
    }

    if y < 40000. {
        LAST_VALID_LOCATION.with(|cell| cell.set(Location { x, y, z }));
        LAST_VALID_ROTATION.with(|cell| cell.set(Rotation { pitch: rx, yaw: ry, roll: rz }));
    }else{
        let loc = LAST_VALID_LOCATION.with(|cell| cell.get());
        AMyCharacter::get_player().set_location(loc.x, loc.y, loc.z);
        let rot = LAST_VALID_ROTATION.with(|cell| cell.get());
        AMyCharacter::get_player().set_rotation(rot.pitch, rot.yaw, rot.roll);
    }
}

pub fn bounce_location() {
    let mut state = STATE.lock().unwrap();
    let state = state.as_mut().unwrap();

    if state.last_bounce_update_time_others.elapsed() > Duration::from_millis(4000) {
        return;
    }
    if state.last_bounce_update_time.elapsed() < Duration::from_millis(160) {
        return;
    }
    if state.last_bounce_refresh_slots.elapsed() > Duration::from_millis(4000) {
        state.slots_in_action = state.slots_in_action_new.clone();
        state.slots_in_action_new.clear();
        state.last_bounce_refresh_slots = std::time::Instant::now();
        log!("Updated slots in action: it is now {:?}", state.slots_in_action);
    }

    log!("Saving location for eventual bounc!e to archipelago");
    state.last_bounce_update_time = std::time::Instant::now();

    let location = AMyCharacter::get_player().location();
    state.bounce_locations_xs.push(location.0 as i64);
    state.bounce_locations_ys.push(location.1 as i64);
    state.bounce_locations_zs.push(location.2 as i64);

    // if there are 6 location xs:
    if state.bounce_locations_xs.len() >= 6 * state.bounce_delay_multiplier as usize {

        log!("About to send to  archipelago");

        // generate a location id using current time millis if it does not exist already
        if state.bounce_location_id.is_none() {
            let time_millis = std::time::SystemTime::now()
                .duration_since(std::time::UNIX_EPOCH)
                .unwrap()
                .as_millis();
            let last_6_digits = time_millis % 1_000_000;
            state.bounce_location_id = Some(format!("{}_{}", state.slot, last_6_digits));
        }

        if state.full_bounce_next {
            state
                .rebo_archipelago_tx
                .send(ReboToArchipelago::Bounce { 
                    slots: None,
                    slot: state.slot.clone(),
                    games: Some(vec!["Refunct".to_string()]),
                    playername: state.bounce_location_id.clone().unwrap_or_default(),
                    milliseconds: (1000.0 * state.bounce_delay_multiplier) as i64,
                    x: state.bounce_locations_xs.clone(),
                    y: state.bounce_locations_ys.clone(),
                    z: state.bounce_locations_zs.clone(),
                })
                .unwrap();
        } else {
            let number_of_bounce_slots = state.bounce_active;
            let slots_to_send_to: Vec<i64> = state
                            .slots_in_action
                            .iter()
                            .take(number_of_bounce_slots)
                            .cloned()
                            .collect();
            state
                .rebo_archipelago_tx
                .send(ReboToArchipelago::Bounce { 
                    slots: Some(slots_to_send_to.clone()),
                    slot: state.slot.clone(),
                    games: None,
                    playername: state.bounce_location_id.clone().unwrap_or_default(),
                    milliseconds: (1000.0 * state.bounce_delay_multiplier) as i64,
                    x: state.bounce_locations_xs.clone(),
                    y: state.bounce_locations_ys.clone(),
                    z: state.bounce_locations_zs.clone(),
                })
                .unwrap();
        }
        state.full_bounce_next = false;

        let messages_received_per_second = state.bounces_received_since_last_send as f64 / state.bounce_delay_multiplier;
        let goal_multiplier = f64::max(1.0, messages_received_per_second / 10.0);

        if state.bounce_delay_multiplier < goal_multiplier {
            state.bounce_delay_multiplier += 0.01;
        } else if state.bounce_delay_multiplier > goal_multiplier {
            state.bounce_delay_multiplier = f64::max(1.0, state.bounce_delay_multiplier - 0.01);
        }
        
        state.bounces_received_since_last_send = 0;

        log!("Bounce delay multiplier is now: {:?}", state.bounce_delay_multiplier);

        log!("Sent bounce location to archipelago");
        
        // clear the location xs, ys, zs
        state.bounce_locations_xs.clear();
        state.bounce_locations_ys.clear();
        state.bounce_locations_zs.clear();
    }

}

pub fn tick_platforms_once_per_frame(delta: f64) -> bool {
    tick_platforms(delta as f32)
}

pub fn tick_platform_spawners_once_per_frame(delta: f64) {
    tick_platform_spawners(delta as f32);
}

#[rebo::required_rebo_functions]
extern "rebo" {
    fn element_pressed(index: ElementIndex);
    fn element_released(index: ElementIndex);
    fn on_key_down(key_code: i32, character_code: u32, is_repeat: bool);
    fn on_key_up(key_code: i32, character_code: u32, is_repeat: bool);
    fn on_key_char(character: String, is_repeat: bool);
    fn on_mouse_move(x: i32, y: i32);
    fn draw_hud();
    fn archipelago_disconnected(error_message: String);
    fn on_level_state_change(old: LevelState, new: LevelState);
    fn on_resolution_change();
    fn on_menu_open();
    fn on_wall_jump_input();
    fn archipelago_received_item(index: usize, item_id: usize, starting_index: usize);
    fn archipelago_got_grass();
    fn archipelago_checked_location(id: usize);
    fn archipelago_received_slot_data(name_of_options: String, value_of_options: String);
    fn archipelago_received_slot_data_list_of_ints(name_of_options: String, value_of_options: Vec<i64>);
    fn archipelago_init(gamemode: usize);
    fn archipelago_set_own_id(team: isize, slot: isize);
    fn archipelago_setup_datastorage();
    fn archipelago_register_slot(index: isize, name: String, game: String, slot_type: usize, group_members: Vec<isize>);
    fn archipelago_register_player(team: isize, slot: isize, alias: String, name: String);
    fn archipelago_register_game_item(game_name: String, item_name: String, item_id: String);
    fn archipelago_register_game_location(game_name: String, location_name: String, location_id: String);
    fn archipelago_print_json_message(json_message: ReboPrintJSONMessage);
    fn archipelago_retrieved(key: String, value: String);
    fn archipelago_retrieved_list(key: String, value: Vec<i64>);
    fn archipelago_received_death(source: String, cause: String);
    fn archipelago_received_bounce(slot: i64, playername: String, timenow: i64, milliseconds: i64, xs: Vec<i64>, ys: Vec<i64>, zs: Vec<i64>);
    fn archipelago_tick(time: u64);
    fn block_brawl_tick(time: u64);
    fn ap_log_error(message: String);
}

fn config_path() -> PathBuf {
    let cfg_dir = dirs::config_dir().unwrap()
        .join("refunct-tas");
    if !cfg_dir.is_dir() {
        std::fs::create_dir(&cfg_dir).unwrap();
    }
    cfg_dir
}
pub(super) fn data_path() -> PathBuf {
    let cfg_dir = dirs::data_dir().unwrap()
        .join("refunct-tas");
    if !cfg_dir.is_dir() {
        std::fs::create_dir(&cfg_dir).unwrap();
    }
    cfg_dir
}

#[rebo::function("Tas::load_settings")]
fn load_settings() -> Option<Map<String, String>> {
    let path = config_path().join("settings.json");
    let file = File::open(path).ok()?;
    let map: HashMap<String, String> = serde_json::from_reader(file).unwrap();
    Some(Map::new(map))
}
#[rebo::function("Tas::store_settings")]
fn store_settings(settings: Map<String, String>) {
    let path = config_path().join("settings.json");
    let mut file = File::create(path).unwrap();
    let map: HashMap<_, _> = settings.clone_map();
    serde_json::to_writer_pretty(&mut file, &map).unwrap();
    writeln!(file).unwrap();
}

/// Bitwise-move a param between two ProcessEvent buffers, for property types
/// (FText, FString, ...) that the reflection layer has no Rust wrapper for.
/// Safe only because OwningStructValueWrapper never runs destructors.
unsafe fn move_param(
    src: &StructValueWrapper, src_name: &str,
    dst: &StructValueWrapper, dst_name: &str,
) {
    let src_prop = src.get_field(src_name).prop();
    let dst_prop = dst.get_field(dst_name).prop();
    assert_eq!(src_prop.size(), dst_prop.size());
    ptr::copy_nonoverlapping(
        (src.as_ptr() as *const u8).offset(src_prop.offset()),
        (dst.as_ptr() as *mut u8).offset(dst_prop.offset()),
        src_prop.size(),
    );
}

fn set_outro_text(text: &str) {
    UeScope::with(|scope| {
        let find = |name: &str| scope.iter_global_object_array()
            .filter(|item| item.is_valid())
            .map(|item| item.object())
            .find(|o| o.name() == name);

        let (Some(outro), Some(ktl)) = (find("BP_Outro_C_0"), find("Default__KismetTextLibrary")) else {
            log!("set_outro_text: BP_Outro_C_0 or Default__KismetTextLibrary is not live");
            return;
        };

        // the widget variable is null until the outro's widget tree is constructed.
        // `unwrap_nullable` doesn't help here: for an ObjectProperty it only checks the
        // address of the slot, which is never null - the object pointer inside it can be.
        let title: ObjectWrapper = outro.get_field("Title").unwrap();
        if title.is_null() {
            log!("set_outro_text: outro Title widget not constructed yet");
            return;
        }

        // UKismetTextLibrary::Conv_StringToText(inString) -> FText
        let conv = ktl.class().find_function("Conv_StringToText").unwrap();
        let conv_params = conv.create_argument_struct();
        unsafe {
            let offset = conv_params.get_field("inString").prop().offset();
            // moves the FString in: ProcessEvent's frame owns and destroys it
            ptr::write(
                (conv_params.as_ptr() as *mut u8).offset(offset) as *mut FString,
                FString::from(text),
            );
            conv.call(ktl.as_ptr(), &conv_params);

            // UTextBlock::SetText(InText)
            let set_text = title.class().find_function("SetText").unwrap();
            let params = set_text.create_argument_struct();
            move_param(&conv_params, "ReturnValue", &params, "InText");
            set_text.call(title.as_ptr(), &params);
        }
    });
}

#[rebo::function("Tas::set_outro_text")]
fn set_outro_text_rebo(text: String) {
    set_outro_text(text.as_str());
}

#[derive(Serialize, Deserialize)]
struct Recording {
    version: i32,
    author: String,
    steam_id: u64,
    filename: String,
    frame_count: i64,
    recording_start_timestamp: DateTime<Local>,
    recording_end_timestamp: DateTime<Local>,
    recording_save_timestamp: DateTime<Local>,
    base_speed: f32,
    max_walk_speed: f32,
    max_bonus_speed: f32,
    frames: Vec<RecordFrame>,
}
#[derive(rebo::ExternalType, Serialize, Deserialize, Clone)]
struct RecordFrame {
    delta: f64,
    events: Vec<InputEvent>,
    location: Location,
    rotation: Rotation,
    velocity: Velocity,
    acceleration: Acceleration,
}
#[derive(rebo::ExternalType, Serialize, Deserialize, Clone)]
enum InputEvent {
    KeyPressed(i32),
    KeyReleased(i32),
    MouseMoved(i32, i32),
}
fn recording_path() -> PathBuf {
    let appdata_path = data_path();
    let recording_path = appdata_path.join("recordings/");
    if !recording_path.is_dir() {
        std::fs::create_dir(&recording_path).unwrap();
    }
    recording_path
}
#[rebo::function("Tas::list_recordings")]
fn list_recordings() -> Vec<String> {
    let path = recording_path();
    std::fs::read_dir(path).unwrap().flatten()
        .map(|entry| {
            assert!(entry.file_type().unwrap().is_file());
            entry.file_name().into_string().unwrap()
        }).collect()
}
#[rebo::function("Tas::save_recording")]
fn save_recording(filename: String, frames: Vec<RecordFrame>, recording_start_timestamp: u64, recording_end_timestamp: u64) {
    let recording = Recording {
        version: 1,
        author: AMyCharacter::get_player().get_player_name(),
        steam_id: AMyCharacter::get_player().get_steamid(),
        filename: filename.clone(),
        frame_count: frames.len() as i64,
        recording_start_timestamp: DateTime::from_timestamp_millis(recording_start_timestamp as i64).unwrap().into(),
        recording_end_timestamp: DateTime::from_timestamp_millis(recording_end_timestamp as i64).unwrap().into(),
        recording_save_timestamp: Local::now(),
        base_speed: AMyCharacter::get_base_speed(),
        max_walk_speed: AMyCharacter::get_max_walk_speed(),
        max_bonus_speed: AMyCharacter::get_max_bonus_speed(),
        frames,
    };
    let filename = sanitize_filename::sanitize(filename);
    let path = recording_path().join(filename);
    let file = File::create(path).unwrap();
    serde_json::to_writer_pretty(file, &recording).unwrap();
}
#[rebo::function("Tas::load_recording")]
fn load_recording(filename: String) -> Vec<RecordFrame> {
    let filename = sanitize_filename::sanitize(filename);
    let path = recording_path().join(filename);
    let content = std::fs::read_to_string(path).unwrap();
    let res: Recording = serde_json::from_str(&content).unwrap();
    res.frames
}
#[rebo::function("Tas::remove_recording")]
fn remove_recording(filename: String) -> bool {
    let filename = sanitize_filename::sanitize(filename);
    let path = recording_path().join(filename);
    std::fs::remove_file(path).is_ok()
}

#[rebo::function("Tas::key_down")]
fn key_down(key_code: i32, character_code: u32, is_repeat: bool) {
    let mut state = STATE.lock().unwrap();
    let state = state.as_mut().unwrap();
    state.pressed_keys.insert(key_code);
    state.hooks.fslateapplication.press_key(key_code, character_code, is_repeat);
}
#[rebo::function("Tas::key_up")]
fn key_up(key_code: i32, character_code: u32, is_repeat: bool) {
    let mut state = STATE.lock().unwrap();
    let state = state.as_mut().unwrap();
    state.pressed_keys.remove(&key_code);
    state.hooks.fslateapplication.release_key(key_code, character_code, is_repeat)
}
#[rebo::function("Tas::move_mouse")]
fn move_mouse(x: i32, y: i32) {
    let mut state = STATE.lock().unwrap();
    let state = state.as_mut().unwrap();
    state.hooks.fslateapplication.move_mouse(x, y);
}
#[rebo::function("Tas::get_last_frame_delta")]
fn get_last_frame_delta() -> f64 {
    let delta = STATE.lock().unwrap().as_mut().unwrap().delta;
    match delta {
        Some(delta) => delta,
        None => FApp::delta(),
    }
}
#[rebo::function("Tas::get_delta")]
fn get_delta() -> Option<f64> {
    STATE.lock().unwrap().as_mut().unwrap().delta
}
#[rebo::function("Tas::set_delta")]
fn set_delta(delta: Option<f64>) {
    STATE.lock().unwrap().as_mut().unwrap().delta = delta;
}
#[derive(Debug, Clone, Copy, rebo::ExternalType, Serialize, Deserialize)]
struct Location {
    x: f32,
    y: f32,
    z: f32,
}
#[derive(Debug, Clone, Copy, rebo::ExternalType, Serialize, Deserialize)]
struct LocationY {
    x: f32,
    y: f32,
    z: f32,
    yaw: f32,
}
#[rebo::function("Tas::get_location")]
fn get_location() -> Location {
    let (x, y, z) = AMyCharacter::get_player().location();
    Location { x, y, z }
}
#[rebo::function("Tas::get_location_and_log")]
fn get_location_and_log() {
    let (x, y, z) = AMyCharacter::get_player().location();
    let (pitch, yaw, roll) = AMyCharacter::get_player().rotation();
    log!("LOG location: x={}, y={}, z={}, pitch={}, yaw={}, roll={}, tod={}", x, y, z, pitch, yaw, roll, UWorld::get_time_of_day());
}
#[rebo::function("Tas::set_location")]
fn set_location(loc: Location) {
    log!("TELEPORTED to x={}, y={}, z={}", loc.x, loc.y, loc.z);
    AMyCharacter::get_player().set_location(loc.x, loc.y, loc.z);
}
#[derive(Debug, Clone, Copy, rebo::ExternalType, Serialize, Deserialize)]
struct Size3D {
    x: f32,
    y: f32,
    z: f32,
}
#[derive(Debug, Clone, Copy, rebo::ExternalType, Serialize, Deserialize)]
struct Rotation {
    pitch: f32,
    yaw: f32,
    roll: f32,
}
#[rebo::function("Tas::get_rotation")]
fn get_rotation() -> Rotation {
    let (pitch, yaw, roll) = AMyCharacter::get_player().rotation();
    Rotation { pitch, yaw, roll }
}
#[rebo::function("Tas::set_rotation")]
fn set_rotation(rot: Rotation) {
    AMyCharacter::get_player().set_rotation(rot.pitch, rot.yaw, rot.roll);
}
#[rebo::function("Tas::get_player_name")]
fn get_player_name() -> String {
    AMyCharacter::get_player().get_player_name()
}
#[rebo::function("Tas::get_steamid")]
fn get_steamid() -> u64 {
    AMyCharacter::get_player().get_steamid()
}
#[derive(Debug, Clone, Copy, rebo::ExternalType, Serialize, Deserialize)]
struct Velocity {
    x: f32,
    y: f32,
    z: f32,
}
#[rebo::function("Tas::get_velocity")]
fn get_velocity() -> Velocity {
    let (x, y, z) = AMyCharacter::get_player().velocity();
    Velocity { x, y, z }
}
#[rebo::function("Tas::set_velocity")]
fn set_velocity(vel: Velocity) {
    AMyCharacter::get_player().set_velocity(vel.x, vel.y, vel.z);
}
#[derive(Debug, Clone, Copy, rebo::ExternalType, Serialize, Deserialize)]
struct Acceleration {
    x: f32,
    y: f32,
    z: f32,
}
#[rebo::function("Tas::get_acceleration")]
fn get_acceleration() -> Acceleration {
    let (x, y, z) = AMyCharacter::get_player().acceleration();
    Acceleration { x, y, z }
}
#[rebo::function("Tas::set_acceleration")]
fn set_acceleration(acc: Acceleration) {
    AMyCharacter::get_player().set_acceleration(acc.x, acc.y, acc.z);
}
#[rebo::function("Tas::get_movement_mode")]
fn get_movement_mode() -> u8 {
    AMyCharacter::get_player().movement_mode()
}
#[rebo::function("Tas::set_movement_mode")]
fn set_movement_mode(mode: u8) {
    AMyCharacter::get_player().set_movement_mode(mode);
}
#[rebo::function("Tas::get_max_fly_speed")]
fn get_max_fly_speed() -> f32 {
    AMyCharacter::get_player().max_fly_speed()
}
#[rebo::function("Tas::set_max_fly_speed")]
fn set_max_fly_speed(speed: f32) {
    AMyCharacter::get_player().set_max_fly_speed(speed);
}
#[rebo::function("Tas::get_max_walk_speed")]
fn get_max_walk_speed() -> f32 {
    AMyCharacter::get_max_walk_speed()
}
#[rebo::function("Tas::get_base_speed")]
fn get_base_speed() -> f32 {
    AMyCharacter::get_base_speed()
}
#[rebo::function("Tas::get_max_bonus_speed")]
fn get_max_bonus_speed() -> f32 {
    AMyCharacter::get_max_bonus_speed()
}
#[rebo::function("Tas::get_level_state")]
fn get_level_state() -> LevelState {
    LevelState::get()
}
#[rebo::function("Tas::restart_game")]
fn restart_game() {
    UMyGameInstance::restart_game();
}
#[rebo::function(raw("Tas::wait_for_new_game"))]
fn wait_for_new_game() {
    loop {
        match step_internal(vm, expr_span, Suspend::Return)? {
            Step::Tick => continue,
            Step::NewGame => break,
            Step::Yield => unreachable!("step_internal(StepKind::Step) returned Yield"),
        }
    }
}
#[derive(Debug, Clone, Copy, rebo::ExternalType)]
struct Line {
    startx: f32,
    starty: f32,
    endx: f32,
    endy: f32,
    color: Color,
    thickness: f32,
}
#[derive(Debug, Clone, Copy, rebo::ExternalType)]
pub struct Color {
    pub red: f32,
    pub green: f32,
    pub blue: f32,
    pub alpha: f32,
}
#[rebo::function("Tas::draw_line")]
fn draw_line(line: Line) {
    let color = (line.color.red, line.color.green, line.color.blue, line.color.alpha);
    AMyHud::draw_line(line.startx, line.starty, line.endx, line.endy, color, line.thickness);
}
#[derive(Debug, Clone, rebo::ExternalType)]
struct DrawText {
    text: String,
    color: Color,
    x: f32,
    y: f32,
    scale: f32,
    scale_position: bool,
}
#[rebo::function("Tas::draw_text")]
fn draw_text(text: DrawText) {
    let color = (text.color.red, text.color.green, text.color.blue, text.color.alpha);
    let render_text = replace_unrenderable_chars(text.text);
    AMyHud::draw_text(render_text, color, text.x, text.y, text.scale, text.scale_position);
}
#[rebo::function("Tas::draw_rect")]
fn draw_rect(color: Color, x: f32, y: f32, width: f32, height: f32) {
    let color = FLinearColor { red: color.red, green: color.green, blue: color.blue, alpha: color.alpha };
    AMyHud::draw_rect(color, x, y, width, height);
}
#[rebo::function("Tas::draw_minimap")]
fn draw_minimap(x: f32, y: f32, scale: f32, scale_position: bool) {
    AMyHud::draw_texture_simple(STATE.lock().unwrap().as_ref().unwrap().minimap_texture.as_ref().unwrap(), x, y, scale, scale_position);
}
#[rebo::function("Tas::set_minimap_alpha")]
fn set_minimap_alpha(alpha: f32) {
    let mut lock = STATE.lock().unwrap();
    let state = lock.as_mut().unwrap();
    let mut image = state.current_image.clone();
    for pixel in image.pixels_mut() {
        pixel.0[3] = (255.0 * alpha).round() as u8;
    }
    state.minimap_texture.as_mut().unwrap().set_image(&image);
}
#[derive(Debug, Clone, Copy, rebo::ExternalType)]
struct Size {
    width: i32,
    height: i32,
}
#[rebo::function("Tas::minimap_size")]
fn minimap_size() -> Size {
    let lock = STATE.lock().unwrap();
    let minimap = lock.as_ref().unwrap().minimap_texture.as_ref().unwrap();
    Size {
        width: minimap.width(),
        height: minimap.height(),
    }
}
#[rebo::function("Tas::draw_player_minimap")]
fn draw_player_minimap(x: f32, y: f32, width: f32, height: f32, rotation_degrees: f32, color: Color) {
    let mut lock = STATE.lock().unwrap();
    let state = lock.as_mut().unwrap();
    let color = Rgba([
        (255.0 * color.red).round() as u8,
        (255.0 * color.green).round() as u8,
        (255.0 * color.blue).round() as u8,
        (255.0 * color.alpha).round() as u8,
    ]);
    let texture = &mut state.player_minimap_textures.entry(color)
        .or_insert_with(|| {
            let mut image = state.player_minimap_image.clone();
            for pixel in image.pixels_mut() {
                if *pixel == Rgba([0, 0, 0, 255]) {
                    *pixel = color;
                } else if pixel.0[3] != 0 {
                    pixel.0[3] = color.0[3];
                }
            }
            UTexture2D::create(&image)
        });
    AMyHud::draw_texture(
        texture, x, y, width, height, 0., 0., 1., 1.,
        (1., 1., 1.), EBlendMode::Translucent, 1., false,
        rotation_degrees, 0.5, 0.5
    );
}
#[rebo::function("Tas::player_minimap_size")]
fn player_minimap_size() -> Size {
    let lock = STATE.lock().unwrap();
    let image = &lock.as_ref().unwrap().player_minimap_image;
    Size {
        width: image.width().try_into().unwrap(),
        height: image.height().try_into().unwrap(),
    }
}
#[rebo::function("Tas::set_relocate_image")]
fn set_relocate_image(puzzle_number: i64, seed: f64) -> Vec<f32>{
    let mut lock = STATE.lock().unwrap();
    let state = lock.as_mut().unwrap();
    let mut image;
    if seed < 0. {
        if puzzle_number == 0 {
            image = state.minimap_image.clone();
        } else {
            image = state.soon_image.clone();
        }
        let alpha = - seed - 1.;
        for pixel in image.pixels_mut() {
            pixel.0[3] = (255.0 * alpha) as u8;
        }
        state.current_image = image.clone();
        state.minimap_texture = Some(UTexture2D::create(&image));
        let (width, height) = AMyCharacter::get_player().get_viewport_size();
        state.ui.resize(width.try_into().unwrap(), height.try_into().unwrap());
        state.minimap_texture.as_mut().unwrap().set_image(&image);
        return Vec::new();
    } else{
        let mut possible: Vec<usize> = (0..state.relocate_images.len()).collect();
        let mut random = seed;
        for i in (1..possible.len()).rev() {
            random = (random * 16807.0) % 1.0;
            let j = (random * (i + 1) as f64) as usize;
            possible.swap(i, j);
        }
        let number_1 = possible[0];
        let number_2 = possible[1];
        let number_3 = possible[2];

        let mut number = number_1;
        if puzzle_number == 2 {
            number = number_2;
        }
        if puzzle_number == 3 {
            number = number_3;
        }
        image = state.relocate_images[number].clone();
        for pixel in image.pixels_mut() {
            pixel.0[3] = 255.0 as u8;
        }
        state.current_image = image.clone();
        state.minimap_texture = Some(UTexture2D::create(&image));
        let (width, height) = AMyCharacter::get_player().get_viewport_size();
        state.ui.resize(width.try_into().unwrap(), height.try_into().unwrap());
        state.minimap_texture.as_mut().unwrap().set_image(&image);

        let answertotal = r#"
        LOG location: x=296.14288, y=-948.27704, z=339.25882, pitch=358.2434, yaw=309.2648, roll=0, tod=80.104256
        LOG location: x=-308.19156, y=-3316.9536, z=1589.2604, pitch=324.53073, yaw=40.01359, roll=0, tod=846.89166
        LOG location: x=1108.0057, y=-1629.4592, z=89.2578, pitch=357.25336, yaw=265.3416, roll=0, tod=1238.8625
        LOG location: x=3021.606, y=-3966.153, z=50.14997, pitch=2.2833626, yaw=91.32368, roll=0, tod=535.6305
        LOG location: x=4901.29, y=-207.55959, z=964.2559, pitch=344.62622, yaw=117.809654, roll=0, tod=1250.7474
        LOG location: x=5691.648, y=2489.7778, z=214.26987, pitch=355.96173, yaw=139.43912, roll=0, tod=535.49023
        LOG location: x=1409.0895, y=4909.074, z=89.14999, pitch=358.70554, yaw=46.199352, roll=0, tod=1041.2141
        LOG location: x=-189.7602, y=2911.2566, z=964.2702, pitch=348.09384, yaw=224.69034, roll=0, tod=1398.2634
        LOG location: x=-4726.155, y=131.22993, z=1089.2609, pitch=355.63162, yaw=310.87308, roll=0, tod=946.7359
        LOG location: x=-4274.2656, y=-3730.841, z=1589.2606, pitch=287.77374, yaw=89.67736, roll=0, tod=342.1614
        LOG location: x=-723.5547, y=-2275.3127, z=1589.2604, pitch=286.24695, yaw=245.88414, roll=0, tod=801.2069
        LOG location: x=2623.9465, y=-2249.4426, z=1339.4554, pitch=270.1, yaw=134.88371, roll=0, tod=978.8405
        LOG location: x=654.89355, y=159.00743, z=589.2696, pitch=342.38672, yaw=90.8583, roll=0, tod=1367.8937
        LOG location: x=-2222.1921, y=-2040.7108, z=2089.2686, pitch=326.72284, yaw=43.114628, roll=0, tod=418.73975
        LOG location: x=1785.5194, y=-4347.9307, z=714.27014, pitch=342.88077, yaw=127.883835, roll=0, tod=1037.8018
        LOG location: x=4714.165, y=-4776.981, z=214.25882, pitch=350.6956, yaw=121.89123, roll=0, tod=329.21628
        LOG location: x=4534.1357, y=-999.16797, z=464.27017, pitch=340.175, yaw=201.16408, roll=0, tod=156.76347
        LOG location: x=-215.94527, y=-3436.6284, z=89.14999, pitch=2.2140949, yaw=3.9413183, roll=0, tod=512.4683
        LOG location: x=4049.4683, y=-2141.2075, z=1089.2607, pitch=349.33264, yaw=184.22304, roll=0, tod=891.84827
        LOG location: x=2755.6963, y=-3952.4536, z=714.2702, pitch=2.35883, yaw=69.922935, roll=0, tod=1430.7747
        LOG location: x=1981.2139, y=199.87393, z=89.26075, pitch=340.36337, yaw=253.51132, roll=0, tod=456.4832
        LOG location: x=2377.2295, y=-36.141155, z=89.14994, pitch=19.649492, yaw=270.23102, roll=0, tod=883.2434
        LOG location: x=2557.0898, y=2164.4526, z=589.2697, pitch=349.47916, yaw=189.47171, roll=0, tod=27.64837
        LOG location: x=447.54828, y=4621.1797, z=1339.2606, pitch=354.14856, yaw=359.7353, roll=0, tod=297.67276
        LOG location: x=2851.8162, y=3975.3528, z=1839.2605, pitch=335.46695, yaw=226.31793, roll=0, tod=513.02747
        LOG location: x=1401.9482, y=6515.981, z=214.25768, pitch=340.311, yaw=227.98186, roll=0, tod=909.7215
        LOG location: x=-1708.8088, y=4323.0723, z=964.26953, pitch=335.5864, yaw=245.58922, roll=0, tod=1278.1
        LOG location: x=-5596.3, y=349.5709, z=714.27014, pitch=338.00385, yaw=6.7934933, roll=0, tod=971.88776
        LOG location: x=-5058.38, y=-413.76627, z=88.94988, pitch=347.8531, yaw=90.07907, roll=0, tod=1323.2662
        LOG location: x=-1593.013, y=-598.3245, z=89.27018, pitch=15.748639, yaw=197.91927, roll=0, tod=418.31528
        LOG location: x=2124.226, y=1689.5942, z=839.2705, pitch=331.8467, yaw=183.52115, roll=0, tod=777.367
        LOG location: x=429.46487, y=2068.3206, z=964.27026, pitch=333.73962, yaw=31.838465, roll=0, tod=1161.3678
        LOG location: x=-1015.7966, y=829.605, z=89.15002, pitch=358.27087, yaw=224.77844, roll=0, tod=448.77734
        LOG location: x=-3415.4187, y=-4460.248, z=464.25806, pitch=15.808714, yaw=49.97342, roll=0, tod=1050.9618
        LOG location: x=-2320.921, y=-3217.7256, z=339.2697, pitch=341.1843, yaw=20.736256, roll=0, tod=1384.3386
        "#;

        let answers: Vec<Vec<f32>> = answertotal
            .lines()
            .filter(|line| !line.trim().is_empty())
            .map(|line| {
                line.split(',')
                    .map(|part| {
                        part.split('=')
                            .nth(1)
                            .unwrap()
                            .trim()
                            .parse::<f32>()
                            .unwrap()
                    })
                    .collect()
            })
            .collect();

        return answers[number].clone();
    }
}


#[derive(Debug, Clone, Copy, rebo::ExternalType)]
struct Vector {
    x: f32,
    y: f32,
    z: f32,
}
#[rebo::function("Tas::project")]
fn project(vec: Vector) -> Vector {
    let (x, y, z) = AMyHud::project(vec.x, vec.y, vec.z);
    Vector { x, y, z }
}
#[derive(Debug, Clone, Copy, rebo::ExternalType)]
struct TextSize {
    width: f32,
    height: f32,
}
#[rebo::function("Tas::get_text_size")]
fn get_text_size(text: String, scale: f32) -> TextSize {
    let (width, height) = AMyHud::get_text_size(text, scale);
    TextSize { width, height }
}
#[rebo::function("Tas::get_viewport_size")]
fn get_viewport_size() -> Size {
    let (width, height) = AMyCharacter::get_player().get_viewport_size();
    Size { width, height }
}

#[rebo::function("Tas::dash")]
fn dash(dash_velocity: f32, do_downward_dash: bool) {
    let mut state = STATE.lock().unwrap();
    let state = state.as_mut().unwrap();
    if state.dashes_left == 0 {
        return;
    }
    state.dashes_left -= 1;

    let rot = AMyCharacter::get_player().rotation();
    // let mut pitch = rot.0;
    let yaw = rot.1;
    // let roll = rot.2;

    let mut pitch: f32 = 55.0;
    if state.dashes_left == 0 {
        if !do_downward_dash {
            return; // no more dashes left, and not doing downward dash, so return
        }
        pitch = -60.0; // downward dash
    }
    
    let pitch_rad = pitch.to_radians();
    let yaw_rad = yaw.to_radians();
    // let roll_rad = roll.to_radians();
    let dash_x = dash_velocity * pitch_rad.cos() * yaw_rad.cos();
    let dash_y = dash_velocity * pitch_rad.cos() * yaw_rad.sin();
    let dash_z = dash_velocity * pitch_rad.sin();


    // log!("Player rotation pitch={}, yaw={}, roll={}", pitch, yaw, roll);
    // log!("Player rotation pitch_rad={}, yaw_rad={}, roll_rad={}", pitch_rad, yaw_rad, roll_rad);
    // log!("Dash vector x={}, y={}, z={}", dash_x, dash_y, dash_z);

    let current_location = AMyCharacter::get_player().location();
    AMyCharacter::get_player().set_location(
        current_location.0,
        current_location.1,
        current_location.2 + 1.,
    );
    
    // AMyCharacter::get_player().set_velocity(0.0, 0.0, 0.0); // reset current velocity before dashing
    // AMyCharacter::get_player().set_acceleration(0.0, 0.0, 0.0); // reset current velocity before dashing
    AMyCharacter::get_player().set_velocity(dash_x, dash_y, dash_z);
}

#[rebo::function("Tas::spawn_platform_rando_location")]
fn spawn_platform_rando_location(max_loc: f32, max_hei: f32, max_rot: f32, rotate_mode: i32) -> i32 {
    let rx = rand::random::<f32>();
    let ry = rand::random::<f32>();
    let rz = rand::random::<f32>();
    let loc = Location { x: (rx-0.5) * 2. * max_loc as f32, y: (ry-0.5) * 2. * max_loc as f32, z: rz * max_hei as f32 };
    let rot = Rotation {
        pitch: (rand::random::<f32>() -0.5) * 2. * max_rot as f32,
        yaw: (rand::random::<f32>() - 0.5) * 2. * max_rot as f32,
        roll: (rand::random::<f32>() - 0.5) * 2. * max_rot as f32,
    };
    let siz = Size3D { x: 1., y: 1., z: 1. };
    let id = spawn_platform(loc, rot, siz);
    if rotate_mode == 1 {
        let speed = -15.0 + 30.0 * rand::random::<f32>();
        set_rotate_platform(id, loc, rot, siz, Rotation { pitch: 0.0, yaw: speed, roll: 0.0 });
    }
    if rotate_mode == 2 {
        let speed1 = -15.0 + 30.0 * rand::random::<f32>();
        let speed2 = -15.0 + 30.0 * rand::random::<f32>();
        let speed3 = -15.0 + 30.0 * rand::random::<f32>();
        set_rotate_platform(id, loc, rot, siz, Rotation { pitch: speed1, yaw: speed2, roll: speed3 });
    }
    id
}

#[rebo::function("Tas::spawn_platform_rando_location_crazy")]
fn spawn_platform_rando_location_crazy(max_loc: f32, rotate_mode: i32) -> i32 {
    let rx = rand::random::<f32>();
    let ry = rand::random::<f32>();
    let rz = rand::random::<f32>();
    // let sz1 = 1000. + rand::random::<f32>() * 5000.;
    // let sz2 = 1000. + rand::random::<f32>() * 5000.;
    let loc = Location { x: (rx-0.5) * 2. * max_loc as f32, y: (ry-0.5) * 2. * max_loc as f32, z: rz * max_loc as f32 };
    let rot = Rotation {
        pitch: rand::random::<f32>() * 360.0,
        yaw: rand::random::<f32>() * 360.0,
        roll: rand::random::<f32>() * 360.0,
    };
    let siz = Size3D { 
        x: 0.5 + 2.9 * rand::random::<f32>(), 
        y: 0.5 + 2.9 * rand::random::<f32>(), 
        z: 0.5 + 2.9 * rand::random::<f32>() 
    };
    let id = spawn_platform(loc, rot, siz);
    if rotate_mode == 1 {
        let speed = -15.0 + 30.0 * rand::random::<f32>();
        set_rotate_platform(id, loc, rot, siz, Rotation { pitch: 0.0, yaw: speed, roll: 0.0 });
    }
    if rotate_mode == 2 {
        let speed1 = -15.0 + 30.0 * rand::random::<f32>();
        let speed2 = -15.0 + 30.0 * rand::random::<f32>();
        let speed3 = -15.0 + 30.0 * rand::random::<f32>();
        set_rotate_platform(id, loc, rot, siz, Rotation { pitch: speed1, yaw: speed2, roll: speed3 });
    }
    id
}
#[rebo::function("Tas::spawn_platform_rando_location_uw")]
fn spawn_platform_rando_location_uw(rotate_mode: i32) -> i32 {
    let rx = rand::random::<f32>();
    let ry = rand::random::<f32>();
    let rz = rand::random::<f32>();
    // let sz1 = 1000. + rand::random::<f32>() * 5000.;
    // let sz2 = 1000. + rand::random::<f32>() * 5000.;
    let loc = Location { x: (rx-0.5) * 2. * 3000.0, y: (ry-0.5) * 2. * 3000.0, z: -800. - rz * 1600.0 };
    let rot = Rotation {
        pitch: rand::random::<f32>() * 360. as f32,
        yaw: rand::random::<f32>() * 360. as f32,
        roll: rand::random::<f32>() * 360. as f32,
    };

    let siz = Size3D { x: rand::random::<f32>() * 3., y: rand::random::<f32>() * 3., z: rand::random::<f32>() * 2. };
    let id = spawn_platform(loc, rot, siz);
    if rotate_mode == 1 {
        let speed = -15.0 + 30.0 * rand::random::<f32>();
        set_rotate_platform(id, loc, rot, siz, Rotation { pitch: 0.0, yaw: speed, roll: 0.0 });
    }
    if rotate_mode == 2 {
        let speed1 = -15.0 + 30.0 * rand::random::<f32>();
        let speed2 = -15.0 + 30.0 * rand::random::<f32>();
        let speed3 = -15.0 + 30.0 * rand::random::<f32>();
        set_rotate_platform(id, loc, rot, siz, Rotation { pitch: speed1, yaw: speed2, roll: speed3 });
    }
    id
}
#[rebo::function("Tas::spawn_platform_rando_location_2")]
fn spawn_platform_rando_location_2(lx: f32, ly: f32, lz: f32, i: f32, rotate_mode: i32) -> LocationY {
    let rx = lx + 700. * (rand::random::<f32>()-0.4);
    let ry = ly + 600. * (rand::random::<f32>()-0.4);
    let rz = lz + 500. * (rand::random::<f32>()-0.46 + i / 1500.);
    let loc = Location { x: rx, y: ry, z: rz};
    let rot = Rotation {
        pitch: 0.0,
        yaw: 0.0,
        roll: 0.0,
    };
    let siz = Size3D { x: 1., y: 1., z: 1. };
    let id = spawn_platform(loc, rot, siz);
    if rotate_mode == 1 {
        let speed = -15.0 + 30.0 * rand::random::<f32>();
        set_rotate_platform(id, loc, rot, siz, Rotation { pitch: 0.0, yaw: speed, roll: 0.0 });
    }
    if rotate_mode == 2 {
        let speed1 = -15.0 + 30.0 * rand::random::<f32>();
        let speed2 = -15.0 + 30.0 * rand::random::<f32>();
        let speed3 = -15.0 + 30.0 * rand::random::<f32>();
        set_rotate_platform(id, loc, rot, siz, Rotation { pitch: speed1, yaw: speed2, roll: speed3 });
    }
    LocationY { x: rx, y: ry, z: rz, yaw: 0.0 }
}

#[rebo::function("Tas::spawn_platform_rando_location_3")]
fn spawn_platform_rando_location_3(lx: f32, ly: f32, lz: f32, i: f32, rotate_mode: i32) -> LocationY {
    // Simulate clustered randomness by averaging multiple uniform random values
    let rx = lx + (500.0 * rand::random::<f32>()) * ((0.8 - 0.01 * i) * i + rand::random::<f32>()).sin();
    let ry = ly + (500.0 * rand::random::<f32>()) * ((0.6 - 0.01 * i) * i + rand::random::<f32>()).cos();
    let rz = lz + 250.0 * rand::random::<f32>();
    let loc = Location { x: rx, y: ry, z: rz};
    let rot = Rotation {
        pitch: 0.0,
        yaw: 0.0,
        roll: 0.0,
    };
    let siz = Size3D { x: 1., y: 1., z: 1. };
    let id = spawn_platform(loc, rot, siz);
    if rotate_mode == 1 {
        let speed = -15.0 + 30.0 * rand::random::<f32>();
        set_rotate_platform(id, loc, rot, siz, Rotation { pitch: 0.0, yaw: speed, roll: 0.0 });
    }
    if rotate_mode == 2 {
        let speed1 = -15.0 + 30.0 * rand::random::<f32>();
        let speed2 = -15.0 + 30.0 * rand::random::<f32>();
        let speed3 = -15.0 + 30.0 * rand::random::<f32>();
        set_rotate_platform(id, loc, rot, siz, Rotation { pitch: speed1, yaw: speed2, roll: speed3 });
    }
    LocationY { x: rx, y: ry, z: rz, yaw: 0.0 }
}

#[rebo::function("Tas::spawn_platform_rando_location_4")]
fn spawn_platform_rando_location_4(lx: f32, ly: f32, lz: f32, _i: f32, rotate_mode: i32) -> LocationY {
    // Simulate clustered randomness by averaging multiple uniform random values
    let rx = lx + 400.0 * (rand::random::<f32>() + rand::random::<f32>() + rand::random::<f32>() - 1.5);
    let ry = ly + 400.0 * (rand::random::<f32>() + rand::random::<f32>() + rand::random::<f32>() - 1.5);
    let rz = lz + 100.0 + 100.0 * rand::random::<f32>();
    let loc = Location { x: rx, y: ry, z: rz};
    let rot = Rotation {
        pitch: 0.0,
        yaw: 0.0,
        roll: 0.0,
    };
    let siz = Size3D { x: 1., y: 1., z: 1. };
    let id = spawn_platform(loc, rot, siz);
    if rotate_mode == 1 {
        let speed = -15.0 + 30.0 * rand::random::<f32>();
        set_rotate_platform(id, loc, rot, siz, Rotation { pitch: 0.0, yaw: speed, roll: 0.0 });
    }
    if rotate_mode == 2 {
        let speed1 = -15.0 + 30.0 * rand::random::<f32>();
        let speed2 = -15.0 + 30.0 * rand::random::<f32>();
        let speed3 = -15.0 + 30.0 * rand::random::<f32>();
        set_rotate_platform(id, loc, rot, siz, Rotation { pitch: speed1, yaw: speed2, roll: speed3 });
    }
    LocationY { x: rx, y: ry, z: rz, yaw: 0.0 }
}

#[rebo::function("Tas::spawn_platform_rando_location_5")]
fn spawn_platform_rando_location_5(lx: f32, ly: f32, lz: f32, yaw: f32, _i: f32, rotate_mode: i32) -> LocationY {
    let rx = lx;
    let ry = ly;
    let rz = lz;
    let loc = Location { x: rx, y: ry, z: rz};
    let rot = Rotation {
        pitch: 5.0 + 15.0 * rand::random::<f32>(),
        yaw: yaw - 90.0 + rand::random::<f32>() * 180.0,
        roll: 0.0,
    };
    let siz = Size3D { x: 10.0, y: 0.2, z: 0.2 };
    let _id = spawn_platform(loc, rot, siz);
    if rotate_mode == 1 {
        // somehow the below code doesn't place the platform at the right place... because of the rotation but why...
        // let speed = (5.0 + 10.0 * rand::random::<f32>()) * if rand::random::<bool>() { 1.0 } else { -1.0 };
        // set_rotate_platform(id, loc, rot, siz, Rotation { pitch: 0.0, yaw: speed, roll: 0.0 });
    }
    if rotate_mode == 2 {
        // let's don't :)
    }
    let hlength = 10.0 * 125.0;
    let endx = rx + hlength * rot.pitch.to_radians().cos() * rot.yaw.to_radians().cos();
    let endy = ry + hlength * rot.pitch.to_radians().cos() * rot.yaw.to_radians().sin();
    let endz = rz + hlength * rot.pitch.to_radians().sin();
    LocationY { x: endx, y: endy, z: endz, yaw: rot.yaw }
}

#[rebo::function("Tas::spawn_cube_rando_location")]
fn spawn_cube_rando_location(max: f32, maxh: f32, spawn_platform_below: bool) -> i32 {
    let rx = rand::random::<f32>();
    let ry = rand::random::<f32>();
    let rz = rand::random::<f32>();
    let loc = Location { x: (rx-0.5) * 2. * max as f32, y: (ry-0.5) * 2. * max as f32, z: rz * maxh as f32 };
    if spawn_platform_below {
        let mut platform_loc = loc;
        platform_loc.z -= 125.;
        spawn_platform(platform_loc, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1., y: 1., z: 1. }); // this id won't be returned
    }
    spawn_cube(loc)
}
#[rebo::function("Tas::spawn_cube_rando_location_uw")]
fn spawn_cube_rando_location_uw() -> i32 {
    let rx = rand::random::<f32>();
    let ry = rand::random::<f32>();
    let rz = rand::random::<f32>();
    let loc = Location { x: (rx-0.5) * 2. * 3000.0, y: (ry-0.5) * 2. * 3000.0, z: -1100. - rz * 1600.0 };
    spawn_cube(loc)
}

#[rebo::function("Tas::spawn_platform")]
fn spawn_platform_rebo(loc: Location, rot: Rotation, size: Size3D) -> i32 {
    spawn_platform(loc, rot, size)
}



fn spawn_platform(loc: Location, rot: Rotation, size: Size3D) -> i32 {
    let mut internal_index = -1;

    // if there is a platform in PLATFORMS_GONE, put its index as internal_index:
    PLATFORMS_GONE.with(|gone_list| {
        let mut gone_list = gone_list.borrow_mut();
        if let Some(index) = gone_list.pop() {
            index.set_location_and_rotation_cached(loc.x, loc.y, loc.z, rot.pitch, rot.yaw, rot.roll, size.x, size.y, size.z);
            index.set_size_cached(size.x, size.y, size.z);
            internal_index = index.platform_id;
            PLATFORMS_STATIC.with(|gone_list| {
                gone_list.borrow_mut().push(index);
            });
        }
    });

    if internal_index != -1 {
        // a recycled platform may have had its collision disabled
        find_platform_and(internal_index, |platform| platform.set_collision(true))
            .unwrap_or_else(|e| log!("Could not enable collision for platform {:?}: {}", internal_index, e));
        return internal_index;
    }

    match crate::native::PlatformWrapper::spawn(loc.x - size.x * 125., loc.y - size.y * 125., loc.z - size.z * 125., rot.pitch, rot.yaw, rot.roll) {
        Ok(platform) => {
            let index = platform.internal_index();
            STATE.lock().unwrap().as_mut().unwrap().extra_platforms.push(index);
            // log!("Successfully spawned platform at {:p} with internal index {}", platform.as_ptr(), index);
            internal_index = index;
        }
        // at the end return index
        Err(e) => {
            panic!("Failed to spawn platform: {}", e);
        }
    }

    find_platform_and(internal_index, |platform| platform.set_scale(size.x, size.y, size.z))
        .unwrap_or_else(|e| log!("Could not set scale for platform {:?}: {}", internal_index, e));
    
    let ptr = match find_platform_and(internal_index, |p| p.as_ptr() as *mut UObject) {
        Ok(ptr) => ptr,
        Err(e) => {
            log!("Could not set movement path for platform {:?}: {}", internal_index, e);
            return internal_index;
        }
    };

    PLATFORMS_STATIC.with(|list| {
        let object = unsafe { ObjectWrapper::new(ptr) };
        if let Some(platform) = object.try_upcast::<PlatformWrapper>() {
            let root_component = platform.get_field("RootComponent").unwrap::<ObjectWrapper>();
            if let Some(func) = root_component.class().find_function("K2_SetWorldLocationAndRotation") {
                if let Some(set_size_func) = root_component.class().find_function("SetRelativeScale3D") {
                    list.borrow_mut().push(CachedPlatform {
                        platform_id: internal_index,
                        size: size,
                        root_component_ptr: root_component.as_ptr(),
                        set_location_func_ptr: func.as_ptr() as *mut UObject,
                        set_size_func_ptr: set_size_func.as_ptr() as *mut UObject,

                        movement: None,
                    });
                }
            }
        }
    });
    internal_index
}



#[rebo::function("Tas::destroy_platforms")]
fn destroy_platforms(vanilla: bool, extra: i32) {
    //extra 1 means move to gone list, extra 2 means destroy

    if vanilla {
        // don't :)
    }
    if extra == 2 {
        let non_vanilla_platforms = get_non_vanilla_platforms();
        for p in non_vanilla_platforms {
            destroy_platform(p);
        }
        //clean PLATFORMS_TICK, STATI AND GONE:
        PLATFORMS_STATIC.with(|list| {
            list.borrow_mut().clear();
        });
        PLATFORMS_TICK.with(|list| {
            list.borrow_mut().clear();
        });
        PLATFORMS_GONE.with(|list| {
            list.borrow_mut().clear();
        });
    }
    if extra == 1 {
        // for everything in PLATFORMS_TICK and PLATFORMS_STATIC, set location to 9999 and move to PLATFORMS_GONE
        PLATFORMS_STATIC.with(|list| {
            let mut list = list.borrow_mut();
            for platform in list.drain(..) {
                platform.set_location_and_rotation_cached(99999., 99999., 99999., 0., 0., 0., 1., 1., 1.);
                PLATFORMS_GONE.with(|gone_list| {
                    gone_list.borrow_mut().push(platform);
                });
                log!("A Moved platform to gone list");
            }
        });
        PLATFORMS_TICK.with(|list| {
            let mut list = list.borrow_mut();
            for platform in list.drain(..) {
                platform.set_location_and_rotation_cached(99999., 99999., 99999., 0., 0., 0., 1., 1., 1.);
                PLATFORMS_GONE.with(|gone_list| {
                    gone_list.borrow_mut().push(platform);
                });
                log!("B Moved platform to gone list");
            }
        });
    }
}
#[rebo::function("Tas::destroy_spawners")]
fn destroy_spawners() {
    PLATFORM_SPAWNERS.with(|spawners| {
        spawners.borrow_mut().clear();
    });
}

#[rebo::function("Tas::set_platform_collision")]
fn set_platform_collision(internal_index: i32, collision_enabled: bool) {
    find_platform_and(internal_index, |platform| platform.set_collision(collision_enabled))
        .unwrap_or_else(|e| log!("Could not set collision for platform {:?}: {}", internal_index, e));
}

#[rebo::function("Tas::disable_collision_randomly")]
fn disable_collision_randomly(id1: i32, id2: i32) {
    let random_id = if rand::random() { id1 } else { id2 };
    find_platform_and(random_id, |platform| {
        platform.set_collision(false);
    }).unwrap_or_else(|e| log!("Could not disable collision for platform {:?}: {}", random_id, e));
}

#[rebo::function("Tas::hide_all_objects")]
fn hide_all_objects(hide: bool, unl1: bool, unl2: bool, unl3: bool, unl4: bool, unl5: bool, unl6: bool) {
    UeScope::with(|scope| {
        LEVELS.lock().unwrap().iter().for_each(|level| {
            if unl1 {
                level.platforms.iter().for_each(|platform| {
                    let platform = scope.get(platform);
                    platform.set_collision(!hide);
                    platform.set_hidden(hide);
                });
            }
            if unl2 {
                level.buttons.iter().for_each(|platform| {
                    let platform = scope.get(platform);
                    platform.set_collision(!hide);
                    platform.set_hidden(hide);
                });
            }
            if unl3 {
                level.springpads.iter().for_each(|platform| {
                    let platform = scope.get(platform);
                    platform.set_collision(!hide);
                    platform.set_hidden(hide);
                });
            }
            if unl4 {
                level.lifts.iter().for_each(|platform| {
                    let platform = scope.get(platform);
                    platform.set_collision(!hide);
                    platform.set_hidden(hide);
                });
            }
            if unl5 {
                level.pipes.iter().for_each(|platform| {
                    let platform = scope.get(platform);
                    platform.set_collision(!hide);
                    platform.set_hidden(hide);
                });
            }
            if unl6 {
                level.cubes.iter().for_each(|platform| {
                    let platform = scope.get(platform);
                    platform.set_collision(!hide);
                    platform.set_hidden(hide);
                });
            }
        });
    });
}

#[rebo::function("Tas::dehide_objects")]
fn dehide_objects(objects: Vec<ElementIndex>) {
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();

        for object in objects {
            let Some(level) = levels.get(object.cluster_index) else {
                continue;
            };

            macro_rules! dehide {
                ($list:expr) => {
                    if let Some(element) = $list.get(object.element_index) {
                        let element = scope.get(element);
                        element.set_collision(true);
                        element.set_hidden(false);
                    }
                };
            }

            match object.element_type {
                ElementType::Platform => dehide!(level.platforms),
                ElementType::Cube => dehide!(level.cubes),
                ElementType::Button => dehide!(level.buttons),
                ElementType::Lift => dehide!(level.lifts),
                ElementType::Pipe => dehide!(level.pipes),
                ElementType::Springpad => dehide!(level.springpads),
            }
        }
    });
}

#[rebo::function("Tas::hide_objects")]
fn hide_objects(objects: Vec<ElementIndex>) {
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();

        for object in objects {
            let Some(level) = levels.get(object.cluster_index) else {
                continue;
            };

            macro_rules! dehide {
                ($list:expr) => {
                    if let Some(element) = $list.get(object.element_index) {
                        let element = scope.get(element);
                        element.set_collision(false);
                        element.set_hidden(true);
                    }
                };
            }

            match object.element_type {
                ElementType::Platform => dehide!(level.platforms),
                ElementType::Cube => dehide!(level.cubes),
                ElementType::Button => dehide!(level.buttons),
                ElementType::Lift => dehide!(level.lifts),
                ElementType::Pipe => dehide!(level.pipes),
                ElementType::Springpad => dehide!(level.springpads),
            }
        }
    });
}


#[rebo::function("Tas::spawn_vanilla_platform")]
fn spawn_vanilla_platform(cluster_to_find: usize, platform_to_find: usize) {
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        assert_eq!(ORIGINAL_MAP.clusters.len(), levels.len());
        for (cluster_index, (level, cluster)) in levels.iter().zip(&ORIGINAL_MAP.clusters).enumerate() {
            level.platforms.iter().zip(&cluster.platforms).enumerate().for_each(|(element_index, _)| {
                if cluster_index == cluster_to_find-1 && element_index == platform_to_find-1 {
                    let platform = scope.get(&level.platforms[element_index]);
                    platform.set_collision(true);
                    platform.set_hidden(false);
                }
            });
        }
    });
}

#[rebo::function("Tas::spawn_cube")]
fn spawn_cube_rebo(loc: Location) -> i32 {
    spawn_cube(loc)
}
fn spawn_cube(loc: Location) -> i32 {
    match CubeWrapper::spawn(loc.x, loc.y, loc.z) {
        Ok(cube) => {
            let index = cube.internal_index();
            STATE.lock().unwrap().as_mut().unwrap().extra_cubes.push(index);
            log!("Successfully spawned cube at {:p} with internal index {}", cube.as_ptr(), cube.internal_index());
            index
        }
        Err(e) => {
            panic!("Failed to spawn cube: {}", e);
        }
    }
}



fn get_uncollected_vanilla_cubes() -> Vec<i32> {
    UeScope::with(|scope| {
        LEVELS.lock().unwrap().iter().flat_map(|level| {
            level.cubes.iter()
                .filter_map(|&cube| {
                    let cube = scope.get(cube);
                    match cube.is_picked_up() {
                        true => None,
                        false => Some(cube.internal_index())
                    }
                })
                .collect::<Vec<i32>>()
        }).collect::<Vec<i32>>()
    })
}

fn get_uncollected_extra_cubes() -> Vec<i32> {
    let state = STATE.lock().unwrap();

    state.as_ref().unwrap()
        .extra_cubes.iter()
        .filter_map(|&cube_index| {
            match find_cube_and(cube_index, |cube| cube.is_picked_up()) {
                Ok(false) => Some(cube_index),
                Ok(true) | Err(_) => None,
            }
        })
        .collect::<Vec<i32>>()
}

fn get_non_vanilla_platforms() -> Vec<i32> {
    let state = STATE.lock().unwrap();

    state.as_ref().unwrap()
        .extra_platforms.iter()
        .filter_map(|&platform_index| {
            match find_platform_and(platform_index, |_platform| ()) {
                Ok(_) => Some(platform_index),
                Err(_) => None,
            }
        })
        .collect::<Vec<i32>>()
}

#[rebo::function("Tas::reset_cubes")]
fn reset_cubes(vanilla: bool, extra: bool) {
    if vanilla {
        UeScope::with(|scope| {
            LEVELS.lock().unwrap().iter().for_each(|level| {
                level.cubes.iter().for_each(|cube| scope.get(cube).reset());
            });
        });
    }
    if extra {
        let extra_cubes = get_uncollected_extra_cubes();
        log!("Resetting extra cubes: {:?}", extra_cubes);
        for c in extra_cubes {
            maybe_remove_extra_cube(c);
            find_cube_and(c, |cube| cube.reset())
                .unwrap_or_else(|e| log!("Could not reset cube {:?}: {}", c, e));
        }
    }
}

#[rebo::function("Tas::destroy_cubes")]
fn destroy_cubes(vanilla: bool, extra: bool) {
    if vanilla {
        UeScope::with(|scope| {
            LEVELS.lock().unwrap().iter().for_each(|level| {
                level.cubes.iter().for_each(|cube| {
                    let cube = scope.get(cube);
                    cube.pickup();
                    cube.set_color(0., 0., 0.);
                });
            });
        });
    }
    if extra {
        let extra_cubes = get_uncollected_extra_cubes();
        log!("Destroying extra cubes: {:?}", extra_cubes);
        for c in extra_cubes {
            maybe_remove_extra_cube(c);
            find_cube_and(c, |cube| cube._destroy())
                .unwrap_or_else(|e| log!("Could not reset cube {:?}: {}", c, e));
        }
    }
}

#[rebo::function("Tas::get_vanilla_cubes")]
fn get_vanilla_cubes() -> Vec<i32> {
    get_uncollected_vanilla_cubes()
}

#[rebo::function("Tas::get_non_vanilla_cubes")]
fn get_non_vanilla_cubes() -> Vec<i32> {
    get_uncollected_extra_cubes()
}
#[rebo::function("Tas::get_non_vanilla_platforms")]
fn get_non_vanilla_platforms_rebo() -> Vec<i32> {
    get_non_vanilla_platforms()
}
#[rebo::function("Tas::get_all_cubes")]
fn get_all_cubes() -> Vec<i32> {
    let mut cubes = get_uncollected_vanilla_cubes();
    cubes.extend(get_uncollected_extra_cubes());

    cubes
}

fn find_cube_and<R: 'static, F: FnOnce(&CubeWrapper) -> R>(internal_index: i32, f: F) -> Result<R, String> {
    UeScope::with(|scope| {
        let item = scope.object_array().try_get(internal_index)
            .ok_or_else(|| format!("Failed to find cube at index {}", internal_index))?;

        match item.object().try_upcast::<CubeWrapper>() {
            Some(cube) => Ok(f(&cube)),
            None => Err(format!("Failed to find cube {}", internal_index))
        }
    })
}

static PLATFORM_PTR_CACHE: Lazy<std::sync::Mutex<HashMap<i32, usize>>> = Lazy::new(|| std::sync::Mutex::new(HashMap::new()));

fn find_platform_and<R: 'static, F: FnOnce(&PlatformWrapper) -> R>(internal_index: i32, f: F) -> Result<R, String> {
    // try cached pointer first (do not hold the lock while calling into UE)
    if let Some(ptr) = {
        let cache = PLATFORM_PTR_CACHE.lock().unwrap();
        cache.get(&internal_index).copied()
    } {
        let object = unsafe { ObjectWrapper::new(ptr as *mut UObject) };
        if !object.is_null() {
            if let Some(platform) = object.try_upcast::<PlatformWrapper>() {
                return Ok(f(&platform));
            }
        }
        // stale entry -> remove it
        PLATFORM_PTR_CACHE.lock().unwrap().remove(&internal_index);
    }

    // fallback to expensive lookup and populate cache
    UeScope::with(|scope| {
        let item = scope.object_array().try_get(internal_index)
            .ok_or_else(|| format!("Failed to find platform at index {}", internal_index))?;

        match item.object().try_upcast::<PlatformWrapper>() {
            Some(platform) => {
                let ptr = platform.as_ptr() as usize;
                PLATFORM_PTR_CACHE.lock().unwrap().insert(internal_index, ptr);
                Ok(f(&platform))
            }
            None => Err(format!("Failed to find platform {}", internal_index))
        }
    })
}

#[rebo::function("Tas::get_vanilla_cube")]
fn get_vanilla_cube(cluster: usize, element_index: usize) -> Option<i32> {
    UeScope::with(|scope| {
        for (c, level) in LEVELS.lock().unwrap().iter().enumerate() {
            if c != cluster { continue; }

            for (i, cube_index) in level.cubes.iter().enumerate() {
                if i == element_index { return Some(scope.get(cube_index).internal_index()); }
            }
        }

        return None;
    })
}

#[rebo::function("Tas::set_cube_collision")]
fn set_cube_collision(internal_index: i32, collision_enabled: bool) {
    find_cube_and(internal_index, |cube| cube.set_collision(collision_enabled))
        .unwrap_or_else(|e| log!("Could not set collision for cube {:?}: {}", internal_index, e));
}

#[rebo::function("Tas::set_cube_color")]
fn set_cube_color_rebo(internal_index: i32, c: Color) -> i32 {
    set_cube_color(internal_index, c)
}

fn set_cube_color(internal_index: i32, c: Color) -> i32 {
    // Sadly alpha seems to be ignored, so we're just going to silently drop it
    find_cube_and(internal_index, |cube| cube.set_color(c.red, c.green, c.blue))
        .unwrap_or_else(|e| log!("Could not set color for cube {:?}: {}", internal_index, e));
    internal_index
}

#[rebo::function("Tas::set_cube_color_random")]
fn set_cube_color_random(internal_index: i32) {
    find_cube_and(internal_index, |cube| {
        let mut r = rand::random::<f32>();
        let mut g = rand::random::<f32>();
        let mut b = rand::random::<f32>();
        match rand::random::<u8>() % 3 {
            0 => r = 1.0,
            1 => g = 1.0,
            _ => b = 1.0,
        }
        cube.set_color(r, g, b);
    }).unwrap_or_else(|e| log!("Could not set random color for cube {:?}: {}", internal_index, e));
}

#[rebo::function("Tas::set_cube_location")]
fn set_cube_location(internal_index: i32, loc: Location) {
    find_cube_and(internal_index, |cube| cube.set_location(loc.x, loc.y, loc.z))
        .unwrap_or_else(|e| log!("Could not set location for cube {:?}: {}", internal_index, e));
}

#[rebo::function("Tas::set_platform_location")]
fn set_platform_location(internal_index: i32, loc: Location) {
    PLATFORMS_STATIC.with(|list| {
        let mut platforms = list.borrow_mut();

        if let Some(platform) = platforms
            .iter_mut()
            .find(|p| p.platform_id == internal_index)
        {
            platform.set_location_and_rotation_cached(
                loc.x,
                loc.y,
                loc.z,
                0.0, // pitch (unchanged)
                0.0, // yaw   (unchanged)
                0.0, // roll  (unchanged)
                platform.size.x,
                platform.size.y,
                platform.size.z,
            );
        } else {
            log!("Could not set location for platform {}", internal_index);
        }
    });
}

#[rebo::function("Tas::set_platform_scale")]
fn set_platform_scale(internal_index: i32, scale_x: f32, scale_y: f32, scale_z: f32) -> i32 {
    find_platform_and(internal_index, |platform| platform.set_scale(scale_x, scale_y, scale_z))
        .unwrap_or_else(|e| log!("Could not set scale for platform {:?}: {}", internal_index, e));
    internal_index
}

fn block_beat_toggle() {
    let mut state = STATE.lock().unwrap();
    let state = state.as_mut().unwrap();
    
    let list_of_platforms_on = state.block_beat_platforms.clone();
    for p in list_of_platforms_on {
        let on_or_off = state.block_beat_block_phase % p.cycle == p.offset % p.cycle;
        // set platform hidden
        find_platform_and(p.id, |platform | {
            platform.set_hidden(!on_or_off);
            platform.set_collision(on_or_off);
        }).unwrap_or_else(|e| log!("Could not set hidden/collision for platform {:?}: {}", p, e));
    }

    state.block_beat_block_phase = (state.block_beat_block_phase + 1) % 12;
}

fn block_beat_tick(delta: f64) {
    STATE.lock().unwrap().as_mut().unwrap().block_beat_time += delta;

    let speed = 2.0;

    let time = (STATE.lock().unwrap().as_ref().unwrap().block_beat_time * speed) % 8.0;
    log!("Block beat time: {}, phase time: {}", STATE.lock().unwrap().as_ref().unwrap().block_beat_time, time);

    for phase in 0..=7 {
        if time >= phase as f64 && time - delta * speed < phase as f64 {
            log!("Block beat phase: {}", phase);
            if phase == 0 {
                block_beat_toggle();
                UWorld::set_cloud_redness(0.21960786);
            }
            if phase == 5 || phase == 7 {
                UWorld::set_cloud_redness(0.71960786);
            }
            if phase == 6 {
                UWorld::set_cloud_redness(0.21960786);
            }
        }
    }
}

#[derive(Debug, Clone, Copy, rebo::ExternalType, Serialize, Deserialize)]
pub struct PlatformBlockBeat {
    pub id: i32,
    pub offset: i32,
    pub cycle: i32,
}

#[rebo::function("Tas::start_block_beat_timer")]
fn start_block_beat_timer(platforms: Vec<PlatformBlockBeat>) {
    // save list_of_platforms_on
    STATE.lock().unwrap().as_mut().unwrap().block_beat_platforms = platforms;
    STATE.lock().unwrap().as_mut().unwrap().block_beat_enabled = true;
}
#[rebo::function("Tas::stop_block_beat_timer")]
fn stop_block_beat_timer() {
    // save list_of_platforms_on
    STATE.lock().unwrap().as_mut().unwrap().block_beat_platforms.clear();
    STATE.lock().unwrap().as_mut().unwrap().block_beat_enabled = false;
}

struct PlatformMovement {
    speed: f32,
    path: Vec<Location>,
    current_segment: usize,
    end_behavior: u8,
    forward: bool,
    current_loc: Location,
    current_rot: Rotation,
    rotation_delta: Rotation,
}

thread_local! {
    static PLATFORMS_TICK: RefCell<Vec<CachedPlatform>> = RefCell::new(Vec::new());  // moving platforms
    static PLATFORMS_STATIC: RefCell<Vec<CachedPlatform>> = RefCell::new(Vec::new());  // non-moving platforms
    static PLATFORMS_GONE: RefCell<Vec<CachedPlatform>> = RefCell::new(Vec::new());  // destroyed but can be recycled
    static PLATFORM_SPAWNERS: RefCell<Vec<PlatformSpawner>> = RefCell::new(Vec::new());   
    static LAST_VALID_LOCATION: Cell<Location> =
        Cell::new(Location { x: 0.0, y: 0.0, z: 0.0 });
    static LAST_VALID_ROTATION: Cell<Rotation> =
        Cell::new(Rotation { pitch: 0.0, yaw: 0.0, roll: 0.0 });
}

fn set_rotate_platform(internal_index: i32, start_location: Location, start_rotation: Rotation, size: Size3D, rotation_delta: Rotation) {
    set_platform_movement_path(
        internal_index, 
        0.0, 
        vec![vec![start_location.x, start_location.y, start_location.z]], 
        start_location,
        start_rotation,
        size, 
        rotation_delta, 
        0
    );
}

#[rebo::function("Tas::add_platform_spawner")]
fn add_platform_spawner(speed: f32, locations: Vec<Vec<f32>>, size: Size3D, rotation: Rotation, rotation_delta: Rotation, end_behavior: u8, interval: f32) {
    let spawner = PlatformSpawner { speed, locations, size, rotation, rotation_delta, end_behavior, interval: interval, timer: 0. };
    PLATFORM_SPAWNERS.with(|spawners| spawners.borrow_mut().push(spawner));
    log!("Added platform spawner with speed {}, interval {}, end_behavior {}", speed, interval, end_behavior);
}

#[rebo::function("Tas::set_platform_movement_path")]
fn set_platform_movement_path_rebo(internal_index: i32, speed: f32, locations: Vec<Vec<f32>>, end_behavior: u8) -> i32 {
    let first_location = Location { x: locations[0][0], y: locations[0][1], z: locations[0][2] };
    set_platform_movement_path(
        internal_index, 
        speed, 
        locations, 
        first_location,  // current location is set to the first point in the path, but it will be overridden on the first tick, so it doesn't really matter what we set it to
        Rotation { pitch: 0.0, yaw: 0.0, roll: 0.0 },
        Size3D { x: 1., y: 1., z: 1. },
        Rotation { pitch: 1.0, yaw: 0.0, roll: 0.0 }, 
        end_behavior
    )
}
#[rebo::function("Tas::set_platform_movement_path_min_max_speed")]
fn set_platform_movement_path_min_max_speed_rebo(internal_index: i32, min_speed: f32, max_speed: f32, locations: Vec<Vec<f32>>, end_behavior: u8) -> i32 {
    let speed = min_speed + rand::random::<f32>() * (max_speed - min_speed);
    let first_location = Location { x: locations[0][0], y: locations[0][1], z: locations[0][2] };
    set_platform_movement_path(
        internal_index, 
        speed, 
        locations, 
        first_location,  // current location is set to the first point in the path, but it will be overridden on the first tick, so it doesn't really matter what we set it to
        Rotation { pitch: 0.0, yaw: 0.0, roll: 0.0 }, 
        Size3D { x: 1., y: 1., z: 1. },
        Rotation { pitch: 0.0, yaw: 0.0, roll: 0.0 }, 
        end_behavior
    )
}
fn set_platform_movement_path(
    internal_index: i32,
    speed: f32,
    locations: Vec<Vec<f32>>,
    current_loc: Location,
    current_rot: Rotation,
    size: Size3D,
    rotation_delta: Rotation,
    end_behavior: u8,
) -> i32 {

    let path = locations
        .into_iter()
        .map(|v| Location { x: v[0], y: v[1], z: v[2] })
        .collect::<Vec<_>>();

    log!("Setting movement path for platform {:?} with speed {}, end_behavior {}, current_loc {:?}, current_rot {:?}, rotation_delta {:?}", internal_index, speed, end_behavior, current_loc, current_rot, rotation_delta);

    let initial_movement = PlatformMovement {
        speed,
        path: path.clone(),
        current_segment: 0,
        end_behavior,
        forward: true,
        current_loc,
        current_rot,
        rotation_delta,
    };
    
    let ptr = match find_platform_and(internal_index, |p| p.as_ptr() as *mut UObject) {
        Ok(ptr) => ptr,
        Err(e) => {
            log!("Could not set movement path for platform {:?}: {}", internal_index, e);
            return internal_index;
        }
    };

    // remove from "static" or "gone" if it's there, since it will now be ticked
    PLATFORMS_STATIC.with(|static_list| {
        let mut list = static_list.borrow_mut();
        if let Some(pos) = list.iter().position(|p| p.platform_id == internal_index) {
            list.remove(pos);
        }
    });
    PLATFORMS_GONE.with(|gone_list| {
        let mut list = gone_list.borrow_mut();
        if let Some(pos) = list.iter().position(|p| p.platform_id == internal_index) {
            list.remove(pos);
        }
    });

    PLATFORMS_TICK.with(|list| {
        let object = unsafe { ObjectWrapper::new(ptr) };
        if let Some(platform) = object.try_upcast::<PlatformWrapper>() {
            let root_component = platform.get_field("RootComponent").unwrap::<ObjectWrapper>();
            if let Some(set_location_func) = root_component.class().find_function("K2_SetWorldLocationAndRotation") {
                if let Some(set_size_func) = root_component.class().find_function("SetRelativeScale3D") {
                    list.borrow_mut().push(CachedPlatform {
                        platform_id: internal_index,
                        size: size,
                        root_component_ptr: root_component.as_ptr(),
                        set_location_func_ptr: set_location_func.as_ptr() as *mut UObject,
                        set_size_func_ptr: set_size_func.as_ptr() as *mut UObject,
                        movement: Some(initial_movement),
                    });
                }
            }
        }
    });

    internal_index
}


fn tick_platforms(delta_seconds: f32) -> bool {
    let mut deleted_a_platform = false;
    PLATFORMS_TICK.with(|list| {
        let mut platforms = list.borrow_mut();
        let mut i = 0;
        while i < platforms.len() {
            let remove = {
                let entry = &mut platforms[i];
                movement_step_cached(entry, delta_seconds)
            };

            if remove == 2 {
                // remove this platform from PLATFORMS_TICK and add it to PLATFORMS_GONE, so we can keep track of it in case it gets destroyed and we need to remove it from the cache
                let entry = platforms.remove(i);
                entry.set_location_and_rotation_cached(99999., 99999., 99999., 0., 0., 0., 1., 1., 1.);
                PLATFORMS_GONE.with(|gone_list| {
                    gone_list.borrow_mut().push(entry);
                });
                deleted_a_platform = true;
            } else if remove == 1 {
                // move to static list since it doesn't need to be ticked anymore, but keep it in the cache in case it gets destroyed
                let entry = platforms.remove(i);
                PLATFORMS_STATIC.with(|static_list| {
                    static_list.borrow_mut().push(entry);
                });
            } else {
                i += 1;
            }
        }
    });
    deleted_a_platform
}

fn tick_platform_spawners(delta_seconds: f32) {
    PLATFORM_SPAWNERS.with(|spawners| {
        let mut spawners = spawners.borrow_mut();
        for spawner in spawners.iter_mut() {
            spawner.tick(delta_seconds);
        }
    });
}

fn movement_step_cached(platform: &mut CachedPlatform, delta_seconds: f32) -> i32 { 
    // return 0 do nothing -> TICK, 1 stop movement but keep platform -> STATIC, 2 remove platform -> GONE
    // end_behavior:
    // 1 = stop at the end of the path
    // 2 = ping pong back and forth along the path
    // 3 = loop back to the start of the path
    // 4 = stop movement and teleport to very far away at the end of the path (to gone)

    let (path, idx, current_pos, current_rot, rot_delta, speed, end_behavior) = {
        let movement = match &mut platform.movement {
            Some(m) => m,
            None => return 0,
        };
        let path = movement.path.clone();
        let idx = movement.current_segment;
        let current_loc = movement.current_loc;
        let current_rot = movement.current_rot;
        let rot_delta = movement.rotation_delta;
        let speed = movement.speed;
        let end_behavior = movement.end_behavior;
        (path, idx, current_loc, current_rot, rot_delta, speed, end_behavior)
    };

    if idx >= path.len() {
        if end_behavior == 4 {
            return 2;
        }
        if end_behavior == 1 {
            return 1;
        }
        if end_behavior != 0 {
            return 0;
        }
    }

    
    let rot_pitch = current_rot.pitch + rot_delta.pitch * delta_seconds;
    let rot_yaw = current_rot.yaw + rot_delta.yaw * delta_seconds;
    let rot_roll = current_rot.roll + rot_delta.roll * delta_seconds;

    let (cx, cy, cz) = (
        current_pos.x,
        current_pos.y,
        current_pos.z,
    );
    
    let mut target = Location { x: cx, y: cy, z: cz };
    if idx < path.len() {
        target = path[idx];
    }
    let dx = target.x - cx;
    let dy = target.y - cy;
    let dz = target.z - cz;
    let dist_sq = dx*dx + dy*dy + dz*dz;
    let stepp = speed * delta_seconds;



    if (dist_sq <= stepp * stepp || dist_sq <= f32::EPSILON) && end_behavior != 0 {
        platform.set_location_and_rotation_cached(target.x, target.y, target.z, rot_pitch, rot_yaw, rot_roll, platform.size.x, platform.size.y, platform.size.z);
        platform.movement.as_mut().unwrap().current_loc = target;
        platform.movement.as_mut().unwrap().current_rot = Rotation { pitch: rot_pitch, yaw: rot_yaw, roll: rot_roll };

        match end_behavior {
            1 => return 1,  // stop at the end of the path
            2 => {  // ping pong back and forth along the path
                if path.len() <= 1 { return 1; }
                if platform.movement.as_mut().unwrap().forward {
                    if idx + 1 >= path.len() {
                        platform.movement.as_mut().unwrap().forward = false;
                        if idx > 0 { platform.movement.as_mut().unwrap().current_segment -= 1; }
                    } else {
                        platform.movement.as_mut().unwrap().current_segment += 1;
                    }
                } else {
                    if idx == 0 {
                        platform.movement.as_mut().unwrap().forward = true;
                        if path.len() > 1 { platform.movement.as_mut().unwrap().current_segment = 1; }
                    } else {
                        platform.movement.as_mut().unwrap().current_segment -= 1;
                    }
                }
            }
            3 => { // loop back to the start of the path
                if path.len() <= 1 { return 1; }
                platform.movement.as_mut().unwrap().current_segment += 1;
                if platform.movement.as_mut().unwrap().current_segment >= path.len() {
                    platform.movement.as_mut().unwrap().current_segment = 0;
                }
            }
            4 => { // stop movement and teleport to very far away at the end of the path
                platform.movement.as_mut().unwrap().current_segment += 1;  // go to next segment
                if platform.movement.as_mut().unwrap().current_segment >= path.len() {
                    return 2;
                }
            }
            _ => return 2,
        }
    } else {
        let dist = dist_sq.sqrt();
        let mut nx = cx;
        let mut ny = cy;
        let mut nz = cz;
        if dist > 0. {
            nx = cx + dx / dist * stepp;
            ny = cy + dy / dist * stepp;
            nz = cz + dz / dist * stepp;
        }
        // log!("Variables: cx: {}, cy: {}, cz: {}, dx: {}, dy: {}, dz: {}, dist_sq: {}, stepp: {}, dist: {}, nx: {}, ny: {}, nz: {}", cx, cy, cz, dx, dy, dz, dist_sq, stepp, dist, nx, ny, nz);
        platform.set_location_and_rotation_cached(nx, ny, nz, rot_pitch, rot_yaw, rot_roll, platform.size.x, platform.size.y, platform.size.z);
        platform.movement.as_mut().unwrap().current_loc = Location { x: nx, y: ny, z: nz };
        platform.movement.as_mut().unwrap().current_rot = Rotation { pitch: rot_pitch, yaw: rot_yaw, roll: rot_roll };
        // log!("Moving platform {} to ({}, {}, {}) with rotation ({}, {}, {})", platform.platform_id, nx, ny, nz, rot_pitch, rot_yaw, rot_roll);
    }
    0
}


#[rebo::function("Tas::set_cube_rando_location")]
fn set_cube_rando_location(internal_index: i32, max: f32) {
    let rx = (rand::random::<f32>()-0.5) * 2. * max;
    let ry = (rand::random::<f32>()-0.5) * 2. * max;
    let rz = (rand::random::<f32>()-0.5) * 2. * max;
    find_cube_and(internal_index, |cube| cube.set_location(rx, ry, rz))
        .unwrap_or_else(|e| log!("Could not set location for cube {:?}: {}", internal_index, e));
}

#[rebo::function("Tas::set_cube_scale")]
fn set_cube_scale(internal_index: i32, s: f32) -> i32 {
    find_cube_and(internal_index, |cube| cube.set_scale(s))
        .unwrap_or_else(|e| log!("Could not set scale for cube {:?}: {}", internal_index, e));
    internal_index
}

#[rebo::function("Tas::collect_cube")]
fn collect_cube(internal_index: i32) -> i32 {
    maybe_remove_extra_cube(internal_index);
    find_cube_and(internal_index, |cube| cube.pickup())
        .unwrap_or_else(|e| log!("Could not pickup cube {:?}: {}", internal_index, e));
    set_cube_color(internal_index, Color { red: 0., green: 0., blue: 0., alpha: 1. })
}
#[rebo::function("Tas::destroy_platform")]
fn destroy_platform_rebo(internal_index: i32) {

    destroy_platform(internal_index);
}

fn destroy_platform(internal_index: i32) {
    maybe_remove_extra_platform(internal_index);
    let _ = find_platform_and(internal_index, |platform| platform.destroy());
    //look through     PLATFORMS_TICK and remove any entries for this platform, so we don't keep trying to tick it after it's destroyed
    PLATFORMS_TICK.with(|list| {
        let mut platforms = list.borrow_mut();
        platforms.retain(|entry| entry.platform_id != internal_index);
    });
}

pub fn maybe_remove_extra_cube(internal_index: i32) -> bool {
    if let Some(state) = STATE.lock().unwrap().as_mut() {
        if let Some(pos) = state.extra_cubes.iter().position(|i| *i == internal_index) {
            state.extra_cubes.remove(pos);
            return true;
        }
    }
    false
}

pub fn maybe_remove_extra_platform(internal_index: i32) -> bool {
    if let Some(state) = STATE.lock().unwrap().as_mut() {
        if let Some(pos) = state.extra_platforms.iter().position(|i| *i == internal_index) {
            state.extra_platforms.remove(pos);
            return true;
        }
    }
    false
}

#[rebo::function("Tas::abilities_set_pipes")]
fn abilities_set_pipes(enabled: bool) {
    log!("Archipelago: setting pipes to {}", enabled);
    UeScope::with(|scope| {
        for level in LEVELS.lock().unwrap().iter() {
            for pipe in level.pipes.iter() {
                scope.get(pipe).set_enabled(enabled);
            }
        }
    });
}

#[rebo::function("Tas::abilities_set_lifts")]
fn abilities_set_lifts(enabled: bool) {
    log!("Archipelago: setting lifts to {}", enabled);
    UeScope::with(|scope| {
        for level in LEVELS.lock().unwrap().iter() {
            for lift in level.lifts.iter() {
                scope.get(lift).set_enabled(enabled);
            }
        }

        // TODO: figure out why changing this volume occasionally crashes the game
        // let new_volume = if enabled { 1.0 } else { 0.0 };
        // log!("Setting lift sound volume to {}", new_volume);
        // for item in scope.iter_global_object_array() {
        //     let object = item.object();
        //     let obj_name = object.name();
        //
        //     if matches!(obj_name.as_str(), "LiftDownStart_Cue" | "LiftDownStop_Cue" | "LiftUpStart_Cue" | "LiftUpStop_Cue")
        //     {
        //         let volume = object.get_field("VolumeMultiplier").unwrap::<&Cell<f32>>();
        //         volume.set(new_volume);
        //         log!("  Set volume of {} to {new_volume}", obj_name);
        //     }
        // }
    });
}

#[rebo::function("Tas::abilities_set_swim")]
fn abilities_set_swim(enabled: bool) {
    log!("Archipelago: setting swim to {}", enabled);
    if enabled {
        UWorld::set_kill_z(-6000.);
    }else{
        UWorld::set_kill_z(-60.);
    }
}

#[rebo::function("Tas::spawn_pawn")]
fn spawn_pawn(loc: Location, rot: Rotation) -> u32 {
    let my_character = UWorld::spawn_amycharacter(loc.x, loc.y, loc.z, rot.pitch, rot.yaw, rot.roll);
    let id = STATE.lock().unwrap().as_mut().unwrap().pawn_id;
    STATE.lock().unwrap().as_mut().unwrap().pawn_id += 1;
    STATE.lock().unwrap().as_mut().unwrap().pawns.insert(id, my_character);
    id
}
#[rebo::function("Tas::destroy_pawn")]
fn destroy_pawn(pawn_id: u32) {
    let my_character = STATE.lock().unwrap().as_mut().unwrap().pawns.remove(&pawn_id).expect("pawn_id not valid anymore");
    UWorld::destroy_amycharaccter(my_character);
}
#[rebo::function("Tas::move_pawn")]
fn move_pawn(pawn_id: u32, loc: Location) {
    let mut state = STATE.lock().unwrap();
    let state = state.as_mut().unwrap();
    let my_character = state.pawns.get_mut(&pawn_id).expect("pawn_id not valid");
    my_character.set_location(loc.x, loc.y, loc.z);
}
#[rebo::function("Tas::set_pawn_velocity")]
fn set_pawn_velocity(pawn_id: u32, vel: Velocity) {
    let mut state = STATE.lock().unwrap();
    let state = state.as_mut().unwrap();
    let my_character = state.pawns.get_mut(&pawn_id).expect("pawn_id not valid");
    my_character.set_velocity(vel.x, vel.y, vel.z);
}
#[rebo::function("Tas::pawn_location")]
fn pawn_location(pawn_id: u32) -> Location {
    let mut state = STATE.lock().unwrap();
    let state = state.as_mut().unwrap();
    let my_character = state.pawns.get_mut(&pawn_id).expect("pawn_id not valid");
    let (x, y, z) = my_character.location();
    Location { x, y, z }
}


// SERVER / WEBSOCKET

#[derive(rebo::ExternalType)]
enum Server {
    Localhost,
    Remote,
    Testing,
}

// ARCHIPELAGO

#[rebo::function(raw("Tas::archipelago_connect"))]
fn archipelago_connect(server_and_port: String, game: String, slot: String, password: Option<String>) {
    let state = STATE.lock().unwrap();
    let tx = &state.as_ref().unwrap().rebo_archipelago_tx;

    tx.send(ReboToArchipelago::Connect {
        server_and_port, game, slot, password,
        items_handling: ItemsHandlingFlags::OWN_WORLD | ItemsHandlingFlags::STARTING_INVENTORY,
        tags: vec![],
    }).unwrap();

    // Don't request datapackage here anymore
}
#[rebo::function(raw("Tas::archipelago_disconnect"))]
fn archipelago_disconnect() {
    STATE.lock().unwrap().as_ref().unwrap().rebo_archipelago_tx.send(ReboToArchipelago::Disconnect).unwrap();
}
fn archipelago_send_death() {
    // check if the last death link (variable in STATE, you name it) is at least 3 seconds ago,
    // if so, do deathlink and update time
    let mut state = STATE.lock().unwrap();
    let state = state.as_mut().unwrap();

    if state.last_death_link_time.elapsed() < Duration::from_secs(3) {
        log!("Not sending death link because last one was less than 3 seconds ago");
        return;
    }

    state
        .rebo_archipelago_tx
        .send(ReboToArchipelago::SendDeath)
        .unwrap();

    state.last_death_link_time = std::time::Instant::now();
}
#[rebo::function(raw("Tas::archipelago_send_check"))]
fn archipelago_send_check(location_id: i64) {
    // if location_id is already in STATE.checked_locations, do nothing
    log!("Archipelago: sending location check for {}", location_id);
    STATE.lock().unwrap().as_ref().unwrap().rebo_archipelago_tx
        .send(ReboToArchipelago::LocationChecks { locations: vec![location_id] })
        .unwrap();
}
#[rebo::function(raw("Tas::archipelago_goal"))]
fn archipelago_goal() {
    let msg = format!("Archipelago: goal!");
    log!("{}", msg);
    STATE.lock().unwrap().as_ref().unwrap().rebo_stream_tx.send(ReboToStream::Print(msg)).unwrap();
    STATE.lock().unwrap().as_ref().unwrap().rebo_archipelago_tx
        .send(ReboToArchipelago::Goal)
        .unwrap();
}
fn archipelago_ds_set<T>(key: String, default: &T, operations: Vec<DataStorageOperation>) -> Result<(), serde_json::Error> where T: ?Sized + Serialize {
  return Ok(STATE.lock().unwrap().as_ref().unwrap().rebo_archipelago_tx.send(
    ReboToArchipelago::ClientMessage(ClientMessage::Set(Set {
      key,
      default: serde_json::to_value(default)?,
      want_reply: true, // if adding SetNotify this makes updates also cause the get handling
                        // to trigger to make things consistent with the servers view
                        // otherwise it'd still cause a confirmation for the Set to be logged
      operations
    }))
  ).unwrap());
}
#[rebo::function("Tas::archipelago_ds_set_notify")]
fn archipelago_ds_set_notify(
    keys: Vec<String>,
) {
    if let Err(e) = Ok::<(), serde_json::Error>(STATE.lock().unwrap().as_ref().unwrap().rebo_archipelago_tx.send(
        ReboToArchipelago::ClientMessage(ClientMessage::SetNotify(SetNotify {
            keys,
        }))
    ).unwrap()) {
        log!("SetNotify failed: {}", e);
    }
}
#[rebo::function("Tas::archipelago_ds_set_add")]
fn archipelago_ds_set_add(
    key: String,
    default: i64,
    add_value: i64
) {
    let value = match serde_json::to_value(add_value) {
        Ok(v) => v,
        Err(e) => {
            log!("archipelago_ds_set_add failed: {}", e);
            return;
        }
    };
    if let Err(e) = archipelago_ds_set(
        key,
        &default,
        vec![DataStorageOperation::Add(value)],
    ) {
        log!("archipelago_ds_set_add failed: {}", e);
    }
}
#[rebo::function("Tas::archipelago_ds_set_max")]
fn archipelago_ds_set_max(
    key: String,
    default: i64,
    max_value: i64
) {
    let value = match serde_json::to_value(max_value) {
        Ok(v) => v,
        Err(e) => {
            log!("archipelago_ds_set_max failed: {}", e);
            return;
        }
    };
    if let Err(e) = archipelago_ds_set(
        key,
        &default,
        vec![DataStorageOperation::Max(value)],
    ) {
        log!("archipelago_ds_set_max failed: {}", e);
    }
}
#[rebo::function("Tas::archipelago_ds_push")]
fn archipelago_ds_push(
    key: String,
    default: Vec<i64>,
    push_value: i64
) {
    // make a serde list with push_value in it, so just a list with only push_value
    let push_list = vec![serde_json::to_value(push_value).unwrap()];
    if let Err(e) = archipelago_ds_set(
        key,
        &default,
        vec![DataStorageOperation::Add(serde_json::Value::Array(push_list))],
    ) {
        log!("archipelago_ds_push failed: {}", e);
    }
}
#[rebo::function("Tas::archipelago_ds_get")]
fn archipelago_ds_get(keys: Vec<String>) {
    STATE.lock().unwrap().as_ref().unwrap().rebo_archipelago_tx.send(
        ReboToArchipelago::ClientMessage(ClientMessage::Get(Get {
            keys,
        })),
    ).unwrap();
}



#[rebo::function("Tas::get_level")]
fn get_level() -> i32 {
    LevelState::get_level()
}
#[rebo::function("Tas::set_level")]
fn set_level_rebo(level: i32) {
    LevelState::set_level(level);
}

#[rebo::function("Tas::activate_all_buttons")]
fn activate_buttons_rebo() {
    set_all_buttons_enabled(true);
}

#[rebo::function("Tas::deactivate_all_buttons")]
fn deactivate_buttons_rebo() {
    set_all_buttons_enabled(false);
}

#[rebo::function("Tas::set_button_enabled")]
fn set_button_enabled_rebo(cluster_index: usize, button_index: usize, active: bool) {
    set_button_enabled(cluster_index, button_index, active);
}

fn set_all_buttons_enabled(active: bool) {
    let levels = LEVELS.lock().unwrap();
    UeScope::with(|scope| {
        for level in levels.iter() {
            for button_index in level.buttons.iter() {
                scope.get(*button_index).set_enabled(active);
            }
        }
    });
}

fn set_button_enabled(cluster_index: usize, button_index: usize, active: bool) {
    let levels = LEVELS.lock().unwrap();
    UeScope::with(|scope| {
        let button_index = levels[cluster_index].buttons[button_index];
        scope.get(button_index).set_enabled(active);
    })
}

#[rebo::function("Tas::archipelago_raise_cluster")]
fn raise_cluster_rebo(cluster_index: i32) {
    raise_cluster(cluster_index);
}

fn raise_cluster(cluster_index: i32) {
    // set current level to the one before the level we want to trigger
    LevelState::set_level(cluster_index - 1);
    UMyGameInstance::raise_next_level();
    LevelState::set_level(-10000);
}

#[rebo::function("Tas::raise_next_cluster")]
fn raise_next_cluster() {
    UMyGameInstance::raise_next_level();
}


#[rebo::function("Tas::get_rando_sample")]
fn get_rando_sample(list: Vec<usize>, amount: usize) -> Vec<usize> {
    let mut candidates: Vec<usize> = list.into_iter().collect();

    // Fisher-Yates shuffle using the current time as a lightweight seed.
    let mut state = SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .unwrap_or_default()
        .as_nanos() as usize;

    for i in (1..candidates.len()).rev() {
        state = state
            .wrapping_mul(1664525)
            .wrapping_add(1013904223);
        let j = state % (i + 1);
        candidates.swap(i, j);
    }

    candidates.truncate(amount);
    candidates
}


#[rebo::function("Tas::get_defunct_rando_sample")]
fn get_defunct_rando_sample(list: Vec<usize>, amount: usize) -> Vec<usize> {
    log!("get_defunct_rando_sample called with list: {:?}, amount: {}", list, amount);
    // pick "amount" random elements from "list" and return them
    // first, exclude candidates based on the following rule:
    // there is an important rule, if the value on the left is in the list and exactly one value on the right is in the list, the value on the right can NOT be selected.
    // collect all of these numbers and after the five rules, remove them from the list.
    //    dependences[131] = [31, 111, 141, 151, 241, 271]
    //    dependences[161] = [21, 171, 281, 282]
    //    dependences[181] = [81]
    //    dependences[182] = [81]
    //    dependences[221] = [31, 111, 121, 201, 301]
    // afterwards sample "amount" and if the list is smaller that is fine, simply return less
    let dependencies: &[(usize, &[usize])] = &[
        (131, &[31, 111, 141, 151, 241, 271]),
        (161, &[21, 171, 281, 282]),
        (181, &[81]),
        (182, &[81]),
        (221, &[31, 111, 121, 201, 301]),
    ];

    let mut excluded = Vec::new();
    for &(left, rights) in dependencies {
        if list.contains(&left) {
            let present: Vec<usize> = rights
                .iter()
                .copied()
                .filter(|value| list.contains(value))
                .collect();
            if present.len() == 1 {
                excluded.push(present[0]);
            }
        }
    }

    let mut candidates: Vec<usize> = list
        .into_iter()
        .filter(|value| !excluded.contains(value))
        .collect();

    // Fisher-Yates shuffle using the current time as a lightweight seed.
    let mut state = SystemTime::now()
        .duration_since(UNIX_EPOCH)
        .unwrap_or_default()
        .as_nanos() as usize;
    for i in (1..candidates.len()).rev() {
        state = state
            .wrapping_mul(1664525)
            .wrapping_add(1013904223);
        let j = state % (i + 1);
        candidates.swap(i, j);
    }

    candidates.truncate(amount);
    candidates
}


#[rebo::function("Tas::trigger_element")]
fn trigger_element(index: ElementIndex) {
    fn add_remove_based_character(actor: &ActorWrapper<'_>) {
        let state = STATE.lock().unwrap();
        let state = state.as_ref().unwrap();
        unsafe {
            let liftbase = actor.as_ptr() as *mut ALiftBaseUE;
            let character = AMyCharacter::get_player().as_ptr();
            state.hooks.aliftbase.add_based_character(liftbase, character);
            state.hooks.aliftbase.remove_based_character(liftbase, character);
        }
    }
    fn collect_cube(actor: &ActorWrapper<'_>) {
        let trigger_fn = actor
            .class()
            .find_function("BndEvt__Trigger_K2Node_ComponentBoundEvent_24_ComponentBeginOverlapSignature__DelegateSignature")
            .unwrap();
        let params = trigger_fn.create_argument_struct();
        let movement = unsafe { ObjectWrapper::new(AMyCharacter::get_player().movement() as *mut UObject) };
        let updated_primitive = movement.get_field("UpdatedPrimitive").unwrap::<ObjectWrapper>();
        let trigger = actor.get_field("Trigger").unwrap::<ObjectWrapper>();
        params.get_field("OverlappedComponent").set_object(&updated_primitive);
        params.get_field("OtherComp").set_object(&trigger);
        params.get_field("OtherActor").set_object(&actor);
        params.get_field("OtherBodyIndex").unwrap::<&Cell<i32>>().set(0);
        unsafe {
            trigger_fn.call(actor.as_ptr(), &params);
        }
    }
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        match index.element_type {
            ElementType::Platform => add_remove_based_character(&*scope.get(levels[index.cluster_index].platforms[index.element_index])),
            ElementType::Cube => collect_cube(&*scope.get(levels[index.cluster_index].cubes[index.element_index])),
            ElementType::Button => add_remove_based_character(&*scope.get(levels[index.cluster_index].buttons[index.element_index])),
            ElementType::Lift => add_remove_based_character(&*scope.get(levels[index.cluster_index].lifts[index.element_index])),
            ElementType::Pipe => (),
            ElementType::Springpad => (),
        }
    });
}

fn trigger_element_by_type(cluster_index: usize, element_type: String, element_index: usize) {
    if element_type == "Button" {
        set_all_buttons_enabled(true);
    }
    trigger_element_by_type_details(cluster_index, element_type.clone(), element_index);
    if element_type == "Button" {
        set_all_buttons_enabled(false);
    }
}

#[rebo::function("Tas::trigger_element_by_type")]
fn trigger_element_by_type_rebo(cluster_index: usize, element_type: String, element_index: usize) {
    trigger_element_by_type(cluster_index, element_type, element_index);
} 

fn trigger_element_by_type_details(cluster_index: usize, element_type: String, element_index: usize) {
    let element_type = element_type.as_str();
    fn add_remove_based_character(actor: &ActorWrapper<'_>) {
        let state = STATE.lock().unwrap();
        let state = state.as_ref().unwrap();
        unsafe {
            let liftbase = actor.as_ptr() as *mut ALiftBaseUE;
            let character = AMyCharacter::get_player().as_ptr();
            state.hooks.aliftbase.add_based_character(liftbase, character);
            state.hooks.aliftbase.remove_based_character(liftbase, character);
        }
    }
    fn collect_cube(actor: &ActorWrapper<'_>) {
        let trigger_fn = actor
            .class()
            .find_function("BndEvt__Trigger_K2Node_ComponentBoundEvent_24_ComponentBeginOverlapSignature__DelegateSignature")
            .unwrap();
        let params = trigger_fn.create_argument_struct();
        let movement = unsafe { ObjectWrapper::new(AMyCharacter::get_player().movement() as *mut UObject) };
        let updated_primitive = movement.get_field("UpdatedPrimitive").unwrap::<ObjectWrapper>();
        let trigger = actor.get_field("Trigger").unwrap::<ObjectWrapper>();
        params.get_field("OverlappedComponent").set_object(&updated_primitive);
        params.get_field("OtherComp").set_object(&trigger);
        params.get_field("OtherActor").set_object(&actor);
        params.get_field("OtherBodyIndex").unwrap::<&Cell<i32>>().set(0);
        unsafe {
            trigger_fn.call(actor.as_ptr(), &params);
        }
    }
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        match element_type {
            "Platform" => add_remove_based_character(&*scope.get(levels[cluster_index].platforms[element_index])),
            "Cube" => collect_cube(&*scope.get(levels[cluster_index].cubes[element_index])),
            "Button" => add_remove_based_character(&*scope.get(levels[cluster_index].buttons[element_index])),
            "Lift" => add_remove_based_character(&*scope.get(levels[cluster_index].lifts[element_index])),
            "Pipe" => (),
            "Springpad" => (),
            _ => panic!("unknown element type: {}", element_type),
        }
    });
}
#[rebo::function("Tas::abilities_set_jump_pads")]
fn abilities_set_jump_pads(enabled: bool) {
    log!("Archipelago: setting jump pads to {}", enabled);
    unsafe {
        let character = ObjectWrapper::new(AMyCharacter::get_player().as_ptr() as *mut UObject);
        if !enabled {  // no jump pads
            character.get_field("LaunchVelocityZ").unwrap::<&Cell<f32>>().set(700.);
        } else {
            character.get_field("LaunchVelocityZ").unwrap::<&Cell<f32>>().set(1979.899);  // default value
        }
    }
}
#[rebo::function("Tas::abilities_set_wall_jump")]
fn abilities_set_wall_jump(wall_jump: i32, change_physics: bool) {
    // 0 is off, 1 is one, 2 is infinite
    // change_physics changes the wall jump angles to make wall jumping not replace ledge grab
    log!("Archipelago: setting wall jump to {}", wall_jump);
    log!("Archipelago: change_physics to {}", change_physics);
    unsafe {
        let character = ObjectWrapper::new(AMyCharacter::get_player().as_ptr() as *mut UObject);

        if wall_jump == 0 {  // no wall jump
            character.get_field("LastWallJumpTime").unwrap::<&Cell<f32>>().set(385738752.);
            character.get_field("MinWallJumpInterval").unwrap::<&Cell<f32>>().set(385738752.);
        } else if wall_jump == 1 {  // just one wall jump
            character.get_field("LastWallJumpTime").unwrap::<&Cell<f32>>().set(-385738752.);
            character.get_field("MinWallJumpInterval").unwrap::<&Cell<f32>>().set(1.);
        } else{  // infinite wall jumps
            character.get_field("LastWallJumpTime").unwrap::<&Cell<f32>>().set(-385738752.);
            character.get_field("MinWallJumpInterval").unwrap::<&Cell<f32>>().set(0.15);  // default value
        }

        if change_physics {
            character.get_field("MinForcedWallJumpAngle").unwrap::<&Cell<f32>>().set(-0.8);
            character.get_field("MinWallJumpAngleDiff").unwrap::<&Cell<f32>>().set(0.8);
            character.get_field("MaxForcedWallJumpAngle").unwrap::<&Cell<f32>>().set(0.8);
        } else {
            character.get_field("MinForcedWallJumpAngle").unwrap::<&Cell<f32>>().set(-0.5);
            character.get_field("MinWallJumpAngleDiff").unwrap::<&Cell<f32>>().set(0.5);
            character.get_field("MaxForcedWallJumpAngle").unwrap::<&Cell<f32>>().set(0.5);
        }
    }
}
#[rebo::function("Tas::abilities_set_ledge_grab")]
fn abilities_set_ledge_grab(ledge_grab: bool) {
    log!("Archipelago: setting ledge grab to {}", ledge_grab);
    unsafe {
        let character = ObjectWrapper::new(AMyCharacter::get_player().as_ptr() as *mut UObject);
        if !ledge_grab {  // no ledge grab
            character.get_field("MaxClimbWallAngle").unwrap::<&Cell<f32>>().set(-385738752.);
        } else {  // yes ledge grab
            character.get_field("MaxClimbWallAngle").unwrap::<&Cell<f32>>().set(-0.5);  // default value
        }
    }
}

#[rebo::function("Tas::trigger_goal_animation")]
fn trigger_goal_animation() {
    log!("Archipelago: triggering goal animation");
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        let jump6 = scope.get(JUMP6_INDEX.get().unwrap());
        let foo = &*scope.get(levels[0].buttons[0]);
        log!("Archipelago: triggering goal animation on {:?} {:?}", jump6.name(), foo.name());
        let fun = jump6.class().find_function("ButtonPressed_Event").unwrap();
        let params = fun.create_argument_struct();
        params.get_field("Reference").set_object(foo.get_object_wrapper());
        unsafe {
            fun.call(jump6.as_ptr(), &params);
        }
    })
}
#[rebo::function("Tas::set_start_seconds")]
fn set_start_seconds(start_seconds: i32) {
    LevelState::set_start_seconds(start_seconds);
}
#[rebo::function("Tas::set_start_partial_seconds")]
fn set_start_partial_seconds(start_partial_seconds: f32) {
    LevelState::set_start_partial_seconds(start_partial_seconds);
}
#[rebo::function("Tas::set_end_seconds")]
fn set_end_seconds(end_seconds: i32) {
    LevelState::set_end_seconds(end_seconds);
}
#[rebo::function("Tas::set_end_partial_seconds")]
fn set_end_partial_seconds(end_partial_seconds: f32) {
    LevelState::set_end_partial_seconds(end_partial_seconds);
}
#[rebo::function("Tas::get_accurate_real_time")]
fn get_accurate_real_time() -> f64 {
    return UGameplayStatics::get_accurate_real_time();
}
#[rebo::function("Tas::is_windows")]
fn is_windows() -> bool {
    cfg!(windows)
}
#[rebo::function("Tas::is_linux")]
fn is_linux() -> bool {
    !cfg!(windows)
}
#[rebo::function("Tas::get_clipboard")]
fn get_clipboard() -> String {
    Clipboard::get().unwrap_or_default()
}
#[rebo::function("Tas::set_clipboard")]
fn set_clipboard(content: String) {
    Clipboard::set(content)
}
#[rebo::function("Tas::show_hud")]
fn show_hud() {
    AMyHud::show_hud();
}

#[rebo::function("Tas::set_all_cluster_speeds")]
fn set_all_cluster_speeds(speed: f32) {
    // initialize before we change anything
    let _ = &*ORIGINAL_MAP;
    UeScope::with(|scope| {
        for level in &*LEVELS.lock().unwrap() {
            scope.get(level.level).set_speed(speed);
        }
    })
}

#[derive(Debug, Clone, Serialize, Deserialize)]
struct RefunctMapV0 {
    clusters: Vec<ClusterV0>,
}
#[derive(Debug, Clone, Serialize, Deserialize)]
struct ClusterV0 {
    platforms: Vec<ElementV0>,
    cubes: Vec<ElementV0>,
    buttons: Vec<ElementV0>,
}
#[derive(Debug, Clone, Serialize, Deserialize)]
struct ElementV0 {
    x: f32,
    y: f32,
    z: f32,
    pitch: f32,
    yaw: f32,
    roll: f32,
    xscale: f32,
    yscale: f32,
    zscale: f32,
}

// Changes since the last released map version:
// - Cluster 25 pipe -> Cluster 24 pipe
// - Cluster 25 springpad -> Cluster 24 springpad
// - Cluster 24 springpad -> Cluster 25 springpad
// - Cluster 26 springpad -> Cluster 25 springpad

fn migrate_v0_to_v1(map: RefunctMapV0) -> RefunctMap {
    fn migrate_element(orig: &RefunctMap, e: ElementV0, index: ElementIndex) -> Element {
        let orig = get_indexed_element(orig, index);
        Element {
            x: e.x,
            y: e.y,
            z: e.z,
            pitch: e.pitch,
            yaw: e.yaw,
            roll: e.roll,
            sizex: e.xscale * orig.sizex,
            sizey: e.yscale * orig.sizey,
            sizez: e.zscale * orig.sizez,
        }
    }
    let orig = &*ORIGINAL_MAP;
    RefunctMap {
        version: 1,
        clusters: map.clusters.into_iter().enumerate().map(|(cluster_index, cluster)| Cluster {
            z: orig.clusters[cluster_index].z,
            rise_speed: orig.clusters[cluster_index].rise_speed,
            platforms: cluster.platforms.into_iter().enumerate().map(|(element_index, e)| migrate_element(&orig, e, ElementIndex { cluster_index, element_type: ElementType::Platform, element_index })).collect(),
            cubes: cluster.cubes.into_iter().enumerate().map(| (element_index, e)| migrate_element(&orig, e, ElementIndex { cluster_index, element_type: ElementType::Cube, element_index })).collect(),
            buttons: cluster.buttons.into_iter().enumerate().map(| (element_index, e)| migrate_element(&orig, e, ElementIndex { cluster_index, element_type: ElementType::Button, element_index })).collect(),
            lifts: orig.clusters[cluster_index].lifts.clone(),
            pipes: orig.clusters[cluster_index].pipes.clone(),
            springpads: orig.clusters[cluster_index].springpads.clone(),
        }).collect(),
    }
}

#[derive(Debug, Clone, Serialize, Deserialize, rebo::ExternalType)]
pub struct RefunctMap {
    version: u32,
    clusters: Vec<Cluster>,
}
#[derive(Debug, Clone, Serialize, Deserialize, rebo::ExternalType)]
struct Cluster {
    z: f32,
    rise_speed: f32,
    platforms: Vec<Element>,
    cubes: Vec<Element>,
    buttons: Vec<Element>,
    lifts: Vec<Element>,
    pipes: Vec<Element>,
    springpads: Vec<Element>,
}
#[derive(Debug, Clone, Serialize, Deserialize, rebo::ExternalType)]
struct Element {
    x: f32,
    y: f32,
    z: f32,
    pitch: f32,
    yaw: f32,
    roll: f32,
    sizex: f32,
    sizey: f32,
    sizez: f32,
}

fn map_path() -> PathBuf {
    let appdata_path = data_path();
    let map_path = appdata_path.join("maps/");
    if !map_path.is_dir() {
        std::fs::create_dir(&map_path).unwrap();
    }
    map_path
}
#[rebo::function("Tas::list_maps")]
fn list_maps() -> Vec<String> {
    let path = map_path();
    std::fs::read_dir(path).unwrap().flatten()
        .filter_map(|entry| {
            match entry.file_type() {
                Ok(file_type) if file_type.is_file() => entry.file_name().into_string().ok(),
                _ => None,
            }
        })
        .collect()
}
#[rebo::function("Tas::load_map")]
fn load_map(filename: String) -> RefunctMap {
    #[derive(Deserialize)]
    struct Version {
        #[serde(default)]
        version: u32,
    }
    let filename = sanitize_filename::sanitize(filename);
    let path = map_path().join(filename);
    let content = std::fs::read_to_string(path).unwrap();
    let version: Version = serde_json::from_str(&content).unwrap();
    let map = match version.version {
        0 => {
            let map = serde_json::from_str(&content).unwrap();
            migrate_v0_to_v1(map)
        }
        1 => serde_json::from_str(&content).unwrap(),
        version => panic!("the map lives in the future (unknown map version {version})"),
    };
    map
}
#[rebo::function("Tas::load_map_included")]
fn load_map_included(filename: String) -> RefunctMap {
    #[derive(Deserialize)]
    struct Version {
        #[serde(default)]
        version: u32,
    }
    let mut content = String::new();
    if filename == "defunct" {
        content = STATE.lock().unwrap().as_ref().unwrap().defunct_map.to_string();
    }
    if filename == "heaven.rmap" {
        content = STATE.lock().unwrap().as_ref().unwrap().heaven_map.to_string();
    }
    if filename == "smol.rmap" {
        content = STATE.lock().unwrap().as_ref().unwrap().smol_map.to_string();
    }
    let version: Version = serde_json::from_str(&content).unwrap();
    let map = match version.version {
        0 => {
            let map = serde_json::from_str(&content).unwrap();
            migrate_v0_to_v1(map)
        }
        1 => serde_json::from_str(&content).unwrap(),
        version => panic!("the map lives in the future (unknown map version {version})"),
    };
    map
}
#[rebo::function("Tas::save_map")]
fn save_map(filename: String, map: RefunctMap) {
    let filename = sanitize_filename::sanitize(filename);
    let path = map_path().join(filename);
    let file = File::create(path).unwrap();
    serde_json::to_writer_pretty(file, &map).unwrap();
}
#[rebo::function("Tas::remove_map")]
fn remove_map(filename: String) -> bool {
    let filename = sanitize_filename::sanitize(filename);
    let path = map_path().join(filename);
    std::fs::remove_file(path).is_ok()
}

fn get_current_map(original: bool) -> RefunctMap {
    UeScope::with(|scope| {
        fn actor_list_to_element_list<'a, T, F>(scope: &'a UeScope, level: &LevelWrapper<'a>, list: &[ObjectIndex<T>], element_type: ElementType, get_orig_size: F) -> Vec<Element>
        where
            T: UeObjectWrapperType,
            T::UeObjectWrapper<'a>: Deref<Target = ActorWrapper<'a>>,
            F: Fn(&ActorWrapper<'a>, ElementIndex) -> (f32, f32, f32),
        {
            list.iter().enumerate().map(|(element_index, actor)| {
                let actor = scope.get(actor);
                let actor = actor.deref();
                let index = ElementIndex { cluster_index: level.level_index(), element_type, element_index };
                let (sizex, sizey, sizez) = get_orig_size(actor, index);
                let (_, _, lz) = level.relative_location();
                let (ax, ay, az) = actor.absolute_location();
                let (pitch, yaw, roll) = actor.relative_rotation();
                let (xscale, yscale, zscale) = actor.relative_scale();
                Element { x: ax, y: ay, z: az - lz, pitch, yaw, roll, sizex: sizex / xscale, sizey: sizey / yscale, sizez: sizez / zscale }
            }).collect()
        }
        let get_orig_size: Box<for<'a> fn(&'a ActorWrapper, _) -> _> = if original {
            Box::new(|actor: &ActorWrapper, _index: ElementIndex| {
                let (_, _, _, hx, hy, hz) = actor.get_actor_bounds();
                // ugly hack for rotated platforms to switch sizex and sizey
                // if they are rotated by 90° or -90°
                let (pitch, yaw, roll) = actor.relative_rotation();
                let (hx, hy) = if (89. < yaw && yaw <= 91.) || (-91. < yaw && yaw < -89.) {
                    (hy, hx)
                } else {
                    (hx, hy)
                };
                // it's never rotated exactly 90° / 180° / -180° / -90° but slightly off
                // like -89.99963 or -179.99976 or 179.99976 or even 0.0033555343
                // we correct that by flooring in those cases
                let (hx, hy) = if pitch.fract() != 0. || yaw.fract() != 0. || roll.fract() != 0. {
                    ((hx * 4.).floor() / 4., (hy * 4.).floor() / 4.)
                } else {
                    (hx, hy)
                };
                (hx*2., hy*2., hz*2.)
            })
        } else {
            Box::new(move |_actor: &ActorWrapper, index: ElementIndex| {
                let e = get_indexed_element(&*ORIGINAL_MAP, index);
                (e.sizex, e.sizey, e.sizez)
            })
        };
        let levels = LEVELS.lock().unwrap();
        let clusters: Vec<Cluster> = levels.iter()
            .map(|level| {
                let level_wrapper = scope.get(level.level);
                Cluster {
                    z: level_wrapper.source_location().2,
                    rise_speed: level_wrapper.speed(),
                    platforms: actor_list_to_element_list(scope, &level_wrapper, &level.platforms, ElementType::Platform, &get_orig_size),
                    cubes: actor_list_to_element_list(scope, &level_wrapper, &level.cubes, ElementType::Cube, &get_orig_size),
                    buttons: actor_list_to_element_list(scope, &level_wrapper, &level.buttons, ElementType::Button, &get_orig_size),
                    lifts: actor_list_to_element_list(scope, &level_wrapper, &level.lifts, ElementType::Lift, &get_orig_size),
                    pipes: actor_list_to_element_list(scope, &level_wrapper, &level.pipes, ElementType::Pipe, &get_orig_size),
                    springpads: actor_list_to_element_list(scope, &level_wrapper, &level.springpads, ElementType::Springpad, &get_orig_size),
                }
            }).collect();
        RefunctMap { version: 1, clusters }
    })
}

#[rebo::function("Tas::current_map")]
fn current_map() -> RefunctMap {
    // initialize original map
    let _ = &*ORIGINAL_MAP;
    get_current_map(false)
}
pub static ORIGINAL_MAP: Lazy<RefunctMap> = Lazy::new(|| get_current_map(true));
#[rebo::function("Tas::original_map")]
fn original_map() -> RefunctMap {
    ORIGINAL_MAP.clone()
}
#[rebo::function("Tas::get_original_element")]
fn get_original_element(index: ElementIndex) -> Element {
    get_indexed_element(&*ORIGINAL_MAP, index)
}
pub fn apply_map_internal(map: &RefunctMap) {
    // initialize before we change anything
    let _ = &*ORIGINAL_MAP;

    fn set_element(scope: &UeScope, levels: &[Level], target_map: &RefunctMap, index: ElementIndex) {
        let level = scope.get(levels[index.cluster_index].level);
        let actor = get_indexed_actor(scope, levels, index);
        let target = get_indexed_element(target_map, index);
        let orig = get_indexed_element(&*ORIGINAL_MAP, index);
        let (_, _, rz) = level.relative_location();
        let (rpitch, ryaw, rroll) = level.relative_rotation();
        let target_location = FVector { x: target.x, y: target.y, z: target.z + rz };
        let target_rotation = FRotator { pitch: target.pitch + rpitch, yaw: target.yaw + ryaw, roll: target.roll + rroll };
        let target_scale = FVector { x: target.sizex / orig.sizex, y: target.sizey / orig.sizey, z: target.sizez / orig.sizez };
        USceneComponent::set_world_location_and_rotation(target_location, target_rotation, &actor);
        USceneComponent::set_world_scale(target_scale, &actor);
    }

    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        assert_eq!(map.clusters.len(), levels.len());
        for (cluster_index, (level, cluster)) in levels.iter().zip(&map.clusters).enumerate() {
            let level_wrapper = scope.get(level.level);
            let (rx, ry, _) = level_wrapper.source_location();
            level_wrapper.set_source_location(rx, ry, cluster.z);
            level_wrapper.set_speed(cluster.rise_speed);
            level.platforms.iter().zip(&cluster.platforms).enumerate().map(|i| (i.0, ElementType::Platform))
                .chain(level.cubes.iter().zip(&cluster.cubes).enumerate().map(|i| (i.0, ElementType::Cube)))
                .chain(level.buttons.iter().zip(&cluster.buttons).enumerate().map(|i| (i.0, ElementType::Button)))
                .chain(level.lifts.iter().zip(&cluster.lifts).enumerate().map(|i| (i.0, ElementType::Lift)))
                .chain(level.pipes.iter().zip(&cluster.pipes).enumerate().map(|i| (i.0, ElementType::Pipe)))
                .chain(level.springpads.iter().zip(&cluster.springpads).enumerate().map(|i| (i.0, ElementType::Springpad)))
                .for_each(|(element_index, element_type)| {
                    let index = ElementIndex { cluster_index, element_type, element_index };
                    set_element(scope, &levels, &map, index);
                });
        }
    })
}
#[rebo::function("Tas::apply_map_only_one")]
fn apply_map_only_one(map: RefunctMap, el: ElementIndex, update_entire_cluster: bool, hide_all_expect_this_cluster: i32) {
    apply_map_internal_only_one(&map, el, update_entire_cluster, hide_all_expect_this_cluster)
}
pub fn apply_map_internal_only_one(map: &RefunctMap, el: ElementIndex, update_entire_cluster: bool, hide_all_expect_this_cluster: i32) {
    // hide_all_expect_this_cluster = 0 -> do nothing
    // hide_all_expect_this_cluster = 1 -> OFF
    // hide_all_expect_this_cluster = 2 -> ON

    // initialize before we change anything
    let _ = &*ORIGINAL_MAP;

    fn set_element(scope: &UeScope, levels: &[Level], target_map: &RefunctMap, index: ElementIndex, hide: i32) {
        let level = scope.get(levels[index.cluster_index].level);
        let actor = get_indexed_actor(scope, levels, index);
        let target = get_indexed_element(target_map, index);
        let orig = get_indexed_element(&*ORIGINAL_MAP, index);
        let (_, _, rz) = level.relative_location();
        let (rpitch, ryaw, rroll) = level.relative_rotation();
        let mut target_location = FVector { x: target.x, y: target.y, z: target.z + rz };
        let target_rotation = FRotator { pitch: target.pitch + rpitch, yaw: target.yaw + ryaw, roll: target.roll + rroll };
        let target_scale = FVector { x: target.sizex / orig.sizex, y: target.sizey / orig.sizey, z: target.sizez / orig.sizez };
        
        if hide == 2 {
            target_location.z = -99999.;
        }
        
        USceneComponent::set_world_location_and_rotation(target_location, target_rotation, &actor);
        USceneComponent::set_world_scale(target_scale, &actor);
        
    }

    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        assert_eq!(map.clusters.len(), levels.len());
        for (cluster_index, (level, cluster)) in levels.iter().zip(&map.clusters).enumerate() {
            let level_wrapper = scope.get(level.level);
            let (rx, ry, _) = level_wrapper.source_location();
            level_wrapper.set_source_location(rx, ry, cluster.z);
            level_wrapper.set_speed(cluster.rise_speed);

            let maybe_apply = |element_index: usize, element_type: ElementType| {
                let index = ElementIndex { cluster_index, element_type, element_index };
                let should_update = index.cluster_index == el.cluster_index && ((index.element_type == el.element_type && index.element_index == el.element_index) || update_entire_cluster);
                let mut should_hide = hide_all_expect_this_cluster;
                if should_hide == 2 && index.cluster_index == el.cluster_index {
                    should_hide = 1;
                }
                
                if should_update || should_hide > 0 {
                    set_element(scope, &levels, &map, index, should_hide);
                }
            };

            if hide_all_expect_this_cluster == 0 && !update_entire_cluster {
                match el.element_type {
                    ElementType::Platform => {
                        level.platforms.iter().zip(&cluster.platforms).enumerate().for_each(|(element_index, _)| {
                            maybe_apply(element_index, ElementType::Platform);
                        });
                    }
                    ElementType::Cube => {
                        level.cubes.iter().zip(&cluster.cubes).enumerate().for_each(|(element_index, _)| {
                            maybe_apply(element_index, ElementType::Cube);
                        });
                    }
                    ElementType::Button => {
                        level.buttons.iter().zip(&cluster.buttons).enumerate().for_each(|(element_index, _)| {
                            maybe_apply(element_index, ElementType::Button);
                        });
                    }
                    ElementType::Lift => {
                        level.lifts.iter().zip(&cluster.lifts).enumerate().for_each(|(element_index, _)| {
                            maybe_apply(element_index, ElementType::Lift);
                        });
                    }
                    ElementType::Pipe => {
                        level.pipes.iter().zip(&cluster.pipes).enumerate().for_each(|(element_index, _)| {
                            maybe_apply(element_index, ElementType::Pipe);
                        });
                    }
                    ElementType::Springpad => {
                        level.springpads.iter().zip(&cluster.springpads).enumerate().for_each(|(element_index, _)| {
                            maybe_apply(element_index, ElementType::Springpad);
                        });
                    }
                }
            } else {
                level.platforms.iter().zip(&cluster.platforms).enumerate().for_each(|(element_index, _)| {
                    maybe_apply(element_index, ElementType::Platform);
                });
                level.cubes.iter().zip(&cluster.cubes).enumerate().for_each(|(element_index, _)| {
                    maybe_apply(element_index, ElementType::Cube);
                });
                level.buttons.iter().zip(&cluster.buttons).enumerate().for_each(|(element_index, _)| {
                    maybe_apply(element_index, ElementType::Button);
                });
                level.lifts.iter().zip(&cluster.lifts).enumerate().for_each(|(element_index, _)| {
                    maybe_apply(element_index, ElementType::Lift);
                });
                level.pipes.iter().zip(&cluster.pipes).enumerate().for_each(|(element_index, _)| {
                    maybe_apply(element_index, ElementType::Pipe);
                });
                level.springpads.iter().zip(&cluster.springpads).enumerate().for_each(|(element_index, _)| {
                    maybe_apply(element_index, ElementType::Springpad);
                });
            }
        }
    })
}
#[rebo::function("Tas::apply_map")]
fn apply_map(map: RefunctMap) {
    apply_map_internal(&map)
}
#[rebo::function("Tas::apply_map_cluster_speeds")]
fn apply_map_cluster_speeds(map: RefunctMap) {
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        assert_eq!(map.clusters.len(), levels.len());
        for (_cluster_index, (level, cluster)) in levels.iter().zip(&map.clusters).enumerate() {
            let level_wrapper = scope.get(level.level);
            level_wrapper.set_speed(cluster.rise_speed);
        }
    })
}
#[rebo::function("Tas::get_looked_at_element_index")]
fn get_looked_at_element_index() -> Option<ElementIndex> {
    let intersected = KismetSystemLibrary::line_trace_single(AMyCharacter::get_player());
    try_find_element_index(intersected as *mut UObject)
}

#[rebo::function("Tas::get_all_elements_in_same_cluster")]
fn get_all_elements_in_same_cluster(index_el: ElementIndex) -> Vec<ElementIndex>{
    let mut list_of_elements = vec![];
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        for (cluster_index, (level, cluster)) in levels.iter().zip(&ORIGINAL_MAP.clusters).enumerate() {
            let level_wrapper = scope.get(level.level);
            let (rx, ry, _) = level_wrapper.source_location();
            level_wrapper.set_source_location(rx, ry, cluster.z);
            level_wrapper.set_speed(cluster.rise_speed);
            level.platforms.iter().zip(&cluster.platforms).enumerate().map(|i| (i.0, ElementType::Platform))
                .chain(level.cubes.iter().zip(&cluster.cubes).enumerate().map(|i| (i.0, ElementType::Cube)))
                .chain(level.buttons.iter().zip(&cluster.buttons).enumerate().map(|i| (i.0, ElementType::Button)))
                .chain(level.lifts.iter().zip(&cluster.lifts).enumerate().map(|i| (i.0, ElementType::Lift)))
                .chain(level.pipes.iter().zip(&cluster.pipes).enumerate().map(|i| (i.0, ElementType::Pipe)))
                .chain(level.springpads.iter().zip(&cluster.springpads).enumerate().map(|i| (i.0, ElementType::Springpad)))
                .for_each(|(element_index, element_type)| {
                    let index = ElementIndex { cluster_index, element_type, element_index };
                    if cluster_index == index_el.cluster_index {
                        list_of_elements.push(index)
                    }
                });
        }
    });
    list_of_elements
}

fn get_indexed_element(map: &RefunctMap, index: ElementIndex) -> Element {
    let level = &map.clusters[index.cluster_index];
    match index.element_type {
        ElementType::Platform => level.platforms[index.element_index].clone(),
        ElementType::Cube => level.cubes[index.element_index].clone(),
        ElementType::Button => level.buttons[index.element_index].clone(),
        ElementType::Lift => level.lifts[index.element_index].clone(),
        ElementType::Pipe => level.pipes[index.element_index].clone(),
        ElementType::Springpad => level.springpads[index.element_index].clone(),
    }
}
fn get_indexed_actor<'a>(scope: &'a UeScope, levels: &[Level], index: ElementIndex) -> ActorWrapper<'a> {
    let level = &levels[index.cluster_index];
    match index.element_type {
        ElementType::Platform => (*scope.get(level.platforms[index.element_index])).clone(),
        ElementType::Cube => (*scope.get(level.cubes[index.element_index])).clone(),
        ElementType::Button => (*scope.get(level.buttons[index.element_index])).clone(),
        ElementType::Lift => (*scope.get(level.lifts[index.element_index])).clone(),
        ElementType::Pipe => (*scope.get(level.pipes[index.element_index])).clone(),
        ElementType::Springpad => (*scope.get(level.springpads[index.element_index])).clone(),
    }
}

#[derive(Debug, Clone, rebo::ExternalType)]
struct Bounds {
    originx: f32,
    originy: f32,
    originz: f32,
    extentx: f32,
    extenty: f32,
    extentz: f32,
}

#[rebo::function("Tas::get_element_bounds")]
fn get_element_bounds(index: ElementIndex) -> Bounds {
    UeScope::with(|scope| {
        let levels = LEVELS.lock().unwrap();
        let actor = get_indexed_actor(scope, &levels, index);
        let (originx, originy, originz, extentx, extenty, extentz) = actor.get_actor_bounds();
        Bounds { originx, originy, originz, extentx, extenty, extentz }
    })
}

#[rebo::function("Tas::enable_player_collision")]
fn enable_player_collision() {
    AActor::set_actor_enable_collision(AMyCharacter::get_player().as_ptr() as *const AActor, true);
}

#[rebo::function("Tas::disable_player_collision")]
fn disable_player_collision() {
    AActor::set_actor_enable_collision(AMyCharacter::get_player().as_ptr() as *const AActor, false);
}

#[rebo::function("Tas::exit_water")]
fn exit_water() {
    AMyCharacter::exit_water();
}
#[rebo::function("Tas::respawn")]
fn respawn() {
    AMyCharacter::respawn();
}
#[rebo::function("Tas::is_death_link_on")]
fn is_death_link_on() -> bool {
    AMyCharacter::has_death_hook()
}
#[rebo::function("Tas::set_death_link")]
fn set_death_link(on: bool) {
    let tags: Vec<String>;
    if on {
        tags = vec![String::from("DeathLink")];
        AMyCharacter::set_death_hook(archipelago_send_death as fn());
    } else {
        tags = vec![];
        AMyCharacter::unset_death_hook();
    }

    let state = STATE.lock().unwrap();
    let tx = &state.as_ref().unwrap().rebo_archipelago_tx;

    tx.send(ReboToArchipelago::ConnectUpdate {
        items_handling: ItemsHandlingFlags::OWN_WORLD | ItemsHandlingFlags::STARTING_INVENTORY,
        tags,
    }).unwrap();
}
#[rebo::function("Tas::open_maps_folder")]
fn open_maps_folder() {
    if let Err(err) = opener::open(&map_path()) {
        log!("Error opening maps folder in file manager: {}", err);
    }
}
#[rebo::function("Tas::open_recordings_folder")]
fn open_recordings_folder() {
    if let Err(err) = opener::open(&recording_path()) {
        log!("Error opening recordings folder in file manager: {}", err);
    }
}
#[rebo::function("Tas::set_lighting_casts_shadows")]
fn set_lighting_casts_shadows(value: bool, def: bool) {
    UWorld::set_lighting_casts_shadows(value);
    if value == def {
        return;
    }
    std::thread::spawn(move || {
        std::thread::sleep(Duration::from_secs(60));
        UWorld::set_lighting_casts_shadows(def);
    });
}
#[rebo::function("Tas::set_sky_light_enabled")]
fn set_sky_light_enabled(enabled: bool, def: bool) {
    UWorld::set_sky_light_enabled(enabled);
    if enabled == def {
        return;
    }
    std::thread::spawn(move || {
        std::thread::sleep(Duration::from_secs(60));
        UWorld::set_sky_light_enabled(def);
    });
}
#[rebo::function("Tas::set_time_dilation")]
fn set_time_dilation(dilation: f32, def: f32) {
    UWorld::set_time_dilation(dilation);
    if dilation == def {
        return;
    }
    std::thread::spawn(move || {
        std::thread::sleep(Duration::from_secs(30));
        UWorld::set_time_dilation(def);
    });
}
#[rebo::function("Tas::set_gravity")]
fn set_gravity(gravity: f32, def: f32) {
    UWorld::set_gravity(gravity);
    let current_location = AMyCharacter::get_player().location();
    AMyCharacter::get_player().set_location(
        current_location.0,
        current_location.1,
        current_location.2 + 100.,
    );
    if gravity == def {
        return;
    }
    std::thread::spawn(move || {
        std::thread::sleep(Duration::from_secs(5));
        UWorld::set_gravity(def);
    });
}
#[rebo::function("Tas::set_camera")]
fn set_camera(camera: u8, def: u8) {
    AMyCharacter::set_camera_mode(camera);
    if camera == def {
        return;
    }
    std::thread::spawn(move || {
        std::thread::sleep(Duration::from_secs(30));
        AMyCharacter::set_camera_mode(def);
    });
}
#[rebo::function("Tas::get_time_of_day")]
fn get_time_of_day() -> f32 {
    UWorld::get_time_of_day()
}
#[rebo::function("Tas::set_time_of_day")]
fn set_time_of_day(time: f32) {
    UWorld::set_time_of_day(time);
}
#[rebo::function("Tas::set_sky_time_speed")]
fn set_sky_time_speed(speed: f32, def: f32) {
    UWorld::set_sky_time_speed(speed);
    if speed == def {
        return;
    }
    std::thread::spawn(move || {
        std::thread::sleep(Duration::from_secs(60));
        UWorld::set_sky_time_speed(def);
    });
}
#[rebo::function("Tas::set_sky_light_brightness")]
fn set_sky_light_brightness(brightness: f32) {
    UWorld::set_sky_light_brightness(brightness);
}
#[rebo::function("Tas::set_sky_light_intensity")]
fn set_sky_light_intensity(intensity: f32) {
    UWorld::set_sky_light_intensity(intensity);
}
#[rebo::function("Tas::set_stars_brightness")]
fn set_stars_brightness(brightness: f32, def: f32) {
    UWorld::set_stars_brightness(brightness);
    if brightness == def {
        return;
    }
    std::thread::spawn(move || {
        std::thread::sleep(Duration::from_secs(60));
        UWorld::set_stars_brightness(def);
    });
}
#[rebo::function("Tas::set_fog_enabled")]
fn set_fog_enabled(enabled: bool, def: bool) {
    UWorld::set_fog_enabled(enabled);
    if enabled == def {
        return;
    }
    std::thread::spawn(move || {
        std::thread::sleep(Duration::from_secs(60));
        UWorld::set_fog_enabled(def);
    });
}
#[rebo::function("Tas::set_sun_redness")]
fn set_sun_redness(redness: f32, def: f32) {
    UWorld::set_sun_redness(redness);
    if redness == def {
        return;
    }
    std::thread::spawn(move || {
        std::thread::sleep(Duration::from_secs(60));
        UWorld::set_sun_redness(def);
    });
}
#[rebo::function("Tas::set_cloud_redness")]
fn set_cloud_redness(red: f32, def: f32) {
    UWorld::set_cloud_redness(red);
    if red == def {
        return;
    }
    std::thread::spawn(move || {
        std::thread::sleep(Duration::from_secs(60));
        UWorld::set_cloud_redness(def);
    });
}
#[rebo::function("Tas::set_reflection_render_scale")]
fn set_reflection_render_scale(render_scale: i32) {
    UWorld::set_reflection_render_scale(render_scale);
}
#[rebo::function("Tas::set_cloud_speed")]
fn set_cloud_speed(speed: f32, def: f32) {
    UWorld::set_cloud_speed(speed);
    if speed == def {
        return;
    }
    std::thread::spawn(move || {
        std::thread::sleep(Duration::from_secs(60));
        UWorld::set_cloud_speed(def);
    });
}
#[rebo::function("Tas::set_outro_time_dilation")]
fn set_outro_time_dilation(dilation: f32) {
    UWorld::set_outro_time_dilation(dilation);
}
#[rebo::function("Tas::set_outro_dilated_duration")]
fn set_outro_dilated_duration(duration: f32) {
    UWorld::set_outro_dilated_duration(duration);
}
#[rebo::function("Tas::set_kill_z")]
fn set_kill_z(kill_z: f32) {
    UWorld::set_kill_z(kill_z);
}
#[rebo::function("Tas::set_gamma")]
fn set_gamma(value: f32) {
    UEngine::set_gamma(value);
}
#[rebo::function("Tas::set_screen_percentage")]
fn set_screen_percentage(percentage: f32, def: f32) {
    UWorld::set_screen_percentage(percentage);
    if percentage == def {
        return;
    }
    std::thread::spawn(move || {
        std::thread::sleep(Duration::from_secs(30));
        UWorld::set_screen_percentage(def);
    });
}
#[rebo::function("Tas::set_reticle_width")]
fn set_reticle_width(width: f32) {
    AMyHud::set_reticle_width(width);
}
#[rebo::function("Tas::set_reticle_height")]
fn set_reticle_height(height: f32) {
    AMyHud::set_reticle_height(height);
}
#[rebo::function("Tas::get_camera_mode")]
fn get_camera_mode() -> u8 {
    AMyCharacter::camera_mode()
}
#[rebo::function("Tas::set_camera_mode")]
fn set_camera_mode(mode: u8) {
    AMyCharacter::set_camera_mode(mode);
}
#[rebo::function("Tas::set_game_rendering_enabled")]
fn set_game_rendering_enabled(enable: bool) {
    FViewport::set_game_rendering_enabled(enable);
}
#[rebo::function("Tas::set_input_mode_game_only")]
fn set_input_mode_game_only() {
    UWidgetBlueprintLibrary::set_input_mode_game_only();
}
#[rebo::function("Tas::set_input_mode_ui_only")]
fn set_input_mode_ui_only() {
    UWidgetBlueprintLibrary::set_input_mode_ui_only();
}
#[rebo::function("Tas::flush_pressed_keys")]
fn flush_pressed_keys() {
    AMyCharacter::flush_pressed_keys();
}
