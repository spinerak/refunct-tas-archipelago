
struct ArchipelagoState {
    ap_connected: bool,
    
    original_map: bool,

    grass: int,
    wall_jump: int,
    ledge_grab: bool,
    swim: bool,
    jump_pads: bool,
    pipes: bool,
    lifts: bool,
    required_grass: int,
    goal_t: string,
    goal_c: int,
    goal_p: int,
    goal_known_start: bool,
    goal_known: bool,
    received_items: List<int>,
    started: int,
    triggered_clusters: List<int>,
    stepped_on_buttons: List<int>,
    self_stepped_on_buttons: List<int>,
    stepped_on_platforms: List<int>,
    collected_cubes: List<int>,
    cubes_options: int,
    extra_cubes_options: int,

    highest_index_received: int,
    has_goaled: bool,
    gamemode: int,

    red_cubes_bag: bool,
    green_cubes_bag: bool,
    blue_cubes_bag: bool,

    extra_cubes_locs: List<int>,
    extra_cubes_int_ids: List<int>,


    unlock_vanilla_minigame: bool,
    done_vanilla_minigame: bool,
    progress_vanilla_minigame: string,


    unlock_seeker_minigame: bool,
    done_seeker_minigame: bool,
    progress_seeker_minigame: string,
    seeker_platforms: List<int>,
    seeker_extra_pressed: List<int>,


    unlock_button_galore_minigame: bool,
    done_button_galore_minigame: bool,
    progress_button_galore_minigame: string,


    unlock_OG_randomizer: bool,
    done_OG_randomizer_minigame: bool,
    progress_OG_randomizer_minigame: string,
    og_randomizer_order: List<int>,
    og_randomizer_index: int,


    block_brawl_mode: int,
    score_block_brawl_reds: int,
    score_block_brawl_blues: int,
    score_block_brawl_greens: int,
    score_block_brawl_yellows: int,
    in_logic_block_brawl_reds: int,
    in_logic_block_brawl_blues: int,
    in_logic_block_brawl_greens: int,
    in_logic_block_brawl_yellows: int,
    score_for_next_block_brawl: int,
    block_brawl_cubes_collected: int,
    block_brawl_cubes_total: int,
    unlock_block_brawl: bool,
    unlock_block_brawl_reds: bool,
    unlock_block_brawl_blues: bool,
    unlock_block_brawl_greens: bool,
    unlock_block_brawl_yellows: bool,
    block_brawl_red_ids: List<int>,
    block_brawl_blue_ids: List<int>,
    block_brawl_green_ids: List<int>,
    block_brawl_yellow_ids: List<int>,
    done_block_brawl_minigame: bool,
    block_brawl_check_in_logic: int,


    climb_current_height: float,

    unlock_climb_line: bool,
    done_climb_line_minigame: bool,
    progress_climb_line_minigame: string,
    climb_line_highscore: float,

    unlock_climb_spiral: bool,
    done_climb_spiral_minigame: bool,
    progress_climb_spiral_minigame: string,
    climb_spiral_highscore: float,

    unlock_climb_chaos: bool,
    done_climb_chaos_minigame: bool,
    progress_climb_chaos_minigame: string,
    climb_chaos_highscore: float,

    unlock_climb_narrow: bool,
    done_climb_narrow_minigame: bool,
    progress_climb_narrow_minigame: string,
    climb_narrow_highscore: float,


    block_blub_alt: bool,
    score_block_blub_reds: int,
    score_block_blub_blues: int,
    score_block_blub_greens: int,
    score_block_blub_yellows: int,
    in_logic_block_blub_reds: int,
    in_logic_block_blub_blues: int,
    in_logic_block_blub_greens: int,
    in_logic_block_blub_yellows: int,
    score_for_next_block_blub: int,
    block_blub_cubes_collected: int,
    block_blub_cubes_total: int,
    unlock_block_blub: bool,
    unlock_block_blub_reds: bool,
    unlock_block_blub_blues: bool,
    unlock_block_blub_greens: bool,
    unlock_block_blub_yellows: bool,
    block_blub_red_ids: List<int>,
    block_blub_blue_ids: List<int>,
    block_blub_green_ids: List<int>,
    block_blub_yellow_ids: List<int>,
    done_block_blub_minigame: bool,
    block_blub_check_in_logic: int,
    

    unlock_refunct_mountain_minigame: bool,
    done_refunct_mountain_minigame: bool,
    progress_refunct_mountain_minigame: string,
    
    unlock_rando_mountain_minigame: bool,
    done_rando_mountain_minigame: bool,
    progress_rando_mountain_minigame: string,
    rando_mountain_order: List<int>,
    rando_mountain_index: int,
    rando_mountain_prev_level: int,
    rando_mountain_prev_prev_level: int,
    rando_mountain_prev_prev_prev_level: int,
    rando_mountain_can_swim: bool,

    block_beat_platforms: List<PlatformBlockBeat>,

    unlock_funny_bridge_game_minigame: bool,
    done_funny_bridge_game_minigame: bool,

    unlock_clique_button: bool,
    got_clique_cube: bool,
    done_clique_button: bool,
    has_clique: bool,
    clique_fillers_collected: int,
    clique_item_id: int,

    
    unlock_custom_minigame: bool,
    done_custom_minigame: bool,
    progress_custom_minigame: string,

    pressed_defunct_buttons: Set<int>,
    possible_defunct_buttons: List<int>,

    unlock_defunct_minigame: bool,
    done_defunct_minigame: bool,
    progress_defunct_minigame: string,

    unlock_defunct_rando_minigame: bool,
    done_defunct_rando_minigame: bool,
    progress_defunct_rando_minigame: string,

    unlock_relocate_minigame: bool,
    done_relocate_minigame: bool,
    progress_relocate_minigame: string,
    progress_relocate_minigame_1: int,
    progress_relocate_minigame_2: int,
    progress_relocate_minigame_3: int,
    puzzle_number_relocate: int,
    relocate_seed: float,
    relocate_x: float,
    relocate_y: float,
    relocate_z: float,
    relocate_pitch: float,
    relocate_yaw: float,


    object_rando_number_of_unlocks: int,
    object_rando_score_in_logic: int,
    object_rando_done: bool,
    object_rando_triggered: List<int>,
    object_rando_score: int,
    object_rando_thresholds: List<int>,
    object_rando_scores: Set<int>,
    object_rando_groups: List<List<int>>,
    object_rando_next_check: string,
    object_rando_max: int,

    
    unlock_memory_of_a_bird_minigame: bool,
    done_memory_of_a_bird_minigame: bool,
    score_memory_of_a_bird_minigame: int,
    progress_memory_of_a_bird_minigame: string,
    memory_of_a_bird_started: int,
    possible_memory_of_a_bird_buttons: List<int>,
    memory_of_a_bird_activated_buttons: Set<int>,
    memory_of_a_bird_pressed_buttons: Set<int>,
    memory_of_a_bird_mode: int,
    memory_of_a_bird_number_buttons: int,


    trollfunct_platforms: List<int>,
    trollfunct_buttons: List<int>,
    trollfunct_pressed: List<int>,
    unlock_trollfunct_minigame: bool,
    done_trollfunct_minigame: bool,
    progress_trollfunct_minigame: string,


    last_platform_c: Option<int>,
    last_platform_p: Option<int>,
    checked_locations: List<int>,
    mod_version: string,
    apworld_version: string,

    triggering_clusters: List<int>,
    last_tick_time: int,
    
    multiplayer_info: Map<string, MultiplayerData>,
    last_bounce_time: int,

    last_r_tick: int,
    r_pressed: bool,
    r_count: int,
    hide_ui: bool,
}

fn fresh_archipelago_state() -> ArchipelagoState {
    ArchipelagoState {
        ap_connected: false,

        original_map: false,

        grass: -10000,
        wall_jump: 0,
        ledge_grab: false,
        swim: false,
        jump_pads: false,
        pipes: false,
        lifts: false,
        required_grass: 1000,
        goal_t: "?",
        goal_c: 100,
        goal_p: 1,
        goal_known_start: false,
        goal_known: false,
        received_items: List::new(),
        started: 0,
        triggered_clusters: List::new(),
        stepped_on_buttons: List::new(),
        self_stepped_on_buttons: List::new(),
        stepped_on_platforms: List::new(),
        collected_cubes: List::new(),
        cubes_options: -1,
        extra_cubes_options: -1,

        highest_index_received: -1,
        has_goaled: false,
        gamemode: 0,

        red_cubes_bag: false,
        green_cubes_bag: false,
        blue_cubes_bag: false,

        extra_cubes_locs: List::new(),
        extra_cubes_int_ids: List::new(),


        unlock_vanilla_minigame: false,
        done_vanilla_minigame: false,
        progress_vanilla_minigame: "0/37",


        unlock_seeker_minigame: false,
        done_seeker_minigame: false,
        progress_seeker_minigame: "0/10",
        seeker_platforms: List::new(),
        seeker_extra_pressed: List::new(),


        unlock_button_galore_minigame: false,
        done_button_galore_minigame: false,
        progress_button_galore_minigame: "0/37",


        unlock_OG_randomizer: false,
        done_OG_randomizer_minigame: false,
        progress_OG_randomizer_minigame: "0/37",
        og_randomizer_index: -1,
        og_randomizer_order: List::new(),


        block_brawl_mode: 0,
        score_block_brawl_reds: 0,
        score_block_brawl_blues: 0,
        score_block_brawl_greens: 0,
        score_block_brawl_yellows: 0,
        in_logic_block_brawl_reds: 0,
        in_logic_block_brawl_blues: 0,
        in_logic_block_brawl_greens: 0,
        in_logic_block_brawl_yellows: 0,
        score_for_next_block_brawl: 1,
        block_brawl_cubes_collected: 0,
        block_brawl_cubes_total: 0,
        unlock_block_brawl: false,
        unlock_block_brawl_reds: false,
        unlock_block_brawl_blues: false,
        unlock_block_brawl_greens: false,
        unlock_block_brawl_yellows: false,
        block_brawl_red_ids: List::new(),
        block_brawl_blue_ids: List::new(),
        block_brawl_green_ids: List::new(),
        block_brawl_yellow_ids: List::new(),
        done_block_brawl_minigame: false,
        block_brawl_check_in_logic: 0,


        climb_current_height: 0.0,

        unlock_climb_line: false,
        done_climb_line_minigame: false,
        progress_climb_line_minigame: "0m/100m",
        climb_line_highscore: 0.0,

        unlock_climb_spiral: false,
        done_climb_spiral_minigame: false,
        progress_climb_spiral_minigame: "0m/100m",
        climb_spiral_highscore: 0.0,

        unlock_climb_chaos: false,
        done_climb_chaos_minigame: false,
        progress_climb_chaos_minigame: "0m/100m",
        climb_chaos_highscore: 0.0,

        unlock_climb_narrow: false,
        done_climb_narrow_minigame: false,
        progress_climb_narrow_minigame: "0m/100m",
        climb_narrow_highscore: 0.0,


        block_blub_alt: false,
        score_block_blub_reds: 0,
        score_block_blub_blues: 0,
        score_block_blub_greens: 0,
        score_block_blub_yellows: 0,
        in_logic_block_blub_reds: 0,
        in_logic_block_blub_blues: 0,
        in_logic_block_blub_greens: 0,
        in_logic_block_blub_yellows: 0,
        score_for_next_block_blub: 1,
        block_blub_cubes_collected: 0,
        block_blub_cubes_total: 0,
        unlock_block_blub: false,
        unlock_block_blub_reds: false,
        unlock_block_blub_blues: false,
        unlock_block_blub_greens: false,
        unlock_block_blub_yellows: false,
        block_blub_red_ids: List::new(),
        block_blub_blue_ids: List::new(),
        block_blub_green_ids: List::new(),
        block_blub_yellow_ids: List::new(),
        done_block_blub_minigame: false,
        block_blub_check_in_logic: 0,

        
        unlock_refunct_mountain_minigame: false,
        done_refunct_mountain_minigame: false,
        progress_refunct_mountain_minigame: "0/37",

        unlock_rando_mountain_minigame: false,
        done_rando_mountain_minigame: false,
        progress_rando_mountain_minigame: "0/37",
        rando_mountain_order: List::new(),
        rando_mountain_index: 0,
        rando_mountain_prev_level: 0,
        rando_mountain_prev_prev_level: 0,
        rando_mountain_prev_prev_prev_level: 0,
        rando_mountain_can_swim: false,
        
        block_beat_platforms: List::new(),

        unlock_funny_bridge_game_minigame: false,
        done_funny_bridge_game_minigame: false,

        unlock_clique_button: false,
        got_clique_cube: false,
        done_clique_button: false,
        has_clique: false,
        clique_fillers_collected: 0,
        clique_item_id: 0,
        
        unlock_custom_minigame: false,
        done_custom_minigame: false,
        progress_custom_minigame: "0/37",

        pressed_defunct_buttons: Set::new(),
        possible_defunct_buttons: List::of(21,31,41,51,61,71,72,81,91,101,102,111,121,131,141,151,161,171,181,182,191,201,211,221,231,241,251,261,262,263,271,281,282,291,301,311),

        unlock_defunct_minigame: false,
        done_defunct_minigame: false,
        progress_defunct_minigame: "0/37",

        unlock_defunct_rando_minigame: false,
        done_defunct_rando_minigame: false,
        progress_defunct_rando_minigame: "0/37",
        
        unlock_relocate_minigame: false,
        done_relocate_minigame: false,
        progress_relocate_minigame: "0/6",
        progress_relocate_minigame_1: 0,
        progress_relocate_minigame_2: 0,
        progress_relocate_minigame_3: 0,
        puzzle_number_relocate: 1,
        relocate_seed: 0.,
        relocate_x: 0.,
        relocate_y: 0.,
        relocate_z: 0.,
        relocate_pitch: 0.,
        relocate_yaw: 0.,

        object_rando_number_of_unlocks: 0,
        object_rando_score_in_logic: 0,
        object_rando_done: false,
        object_rando_triggered: List::new(),
        object_rando_score: 0,
        object_rando_thresholds: List::new(),
        object_rando_scores: Set::new(),
        object_rando_groups: List::new(),
        object_rando_next_check: "?",
        object_rando_max: 0,

        unlock_memory_of_a_bird_minigame: false,
        done_memory_of_a_bird_minigame: false,
        score_memory_of_a_bird_minigame: 0,
        progress_memory_of_a_bird_minigame: "0/3",
        memory_of_a_bird_started: 0,
        possible_memory_of_a_bird_buttons: List::of(11,21,31,41,51,61,71,72,81,91,101,102,111,121,131,141,151,161,171,181,182,191,201,211,221,231,241,251,261,262,263,271,281,282,291,301,311),
        memory_of_a_bird_activated_buttons: Set::new(),
        memory_of_a_bird_pressed_buttons: Set::new(),
        memory_of_a_bird_mode: 0,
        memory_of_a_bird_number_buttons: 3,
        
        trollfunct_platforms: List::new(),
        trollfunct_buttons: List::new(),
        trollfunct_pressed: List::new(),
        unlock_trollfunct_minigame: false,
        done_trollfunct_minigame: false,
        progress_trollfunct_minigame: "",

        last_platform_c: Option::None,
        last_platform_p: Option::None,
        checked_locations: List::new(),
        mod_version: "2.2.0a",
        apworld_version: "",

        triggering_clusters: List::new(),
        last_tick_time: 0,

        multiplayer_info: Map::new(),
        last_bounce_time: 0,

        last_r_tick: 0,
        r_pressed: false,
        r_count: 0,
        hide_ui: false,
    }
}

// other players are shown as platforms centered this far above their reported location
static OTHER_PLAYER_PLATFORM_Z_OFFSET = 20.;
static OTHER_PLAYER_PLATFORM_SIZE = Size3D { x: 0.25, y: 0.25, z: 0.85 };

// other players never collide within this radius of the main game spawn, so they can't block it
static MAIN_GAME_SPAWN = Location { x: -500., y: -1125., z: 90. };
static SPAWN_NO_COLLISION_RADIUS = 350.;

// other players who haven't sent a position for this long (or 3 of their send intervals, if longer) are removed
static OTHER_PLAYER_TIMEOUT_MS = 10000;

struct MultiplayerData {
    slot: int,
    current_location: Location,
    collision_enabled: bool,
    time_start: int,
    milliseconds: int,
    block_id: int,
    locations: List<Location>,
}

static mut ARCHIPELAGO_STATE = fresh_archipelago_state();

// static platforms_with_buttons = List::of(10010101,10010203,10010302,10010404,10010501,10010601,10010701,10010702,10010811,10010906,10011001,10011003,10011108,10011201,10011301,10011403,10011502,10011601,10011702,10011802,10011801,10011905,10012007,10012108,10012202,10012303,10012401,10012505,10012612,10012607,10012609,10012708,10012818,10012808,10012904,10013012,10013102);

static mut ARCHIPELAGO_COMPONENT = Component {
    id: ARCHIPELAGO_COMPONENT_ID,
    conflicts_with: List::of(BLOCK_BRAWL_COMPONENT_ID, MAP_EDITOR_COMPONENT_ID, ARCHIPELAGO_COMPONENT_ID, MULTIPLAYER_COMPONENT_ID, NEW_GAME_100_PERCENT_COMPONENT_ID, NEW_GAME_ALL_BUTTONS_COMPONENT_ID, NEW_GAME_NGG_COMPONENT_ID, PRACTICE_COMPONENT_ID, RANDOMIZER_COMPONENT_ID, TAS_COMPONENT_ID, WINDSCREEN_WIPERS_COMPONENT_ID, ARCHIPELAGO_DISCONNECTED_INFO_COMPONENT_ID),
    tick_mode: TickMode::DontCare,
    requested_delta_time: Option::None,
    error_message: "",
    on_tick: fn() {},
    on_yield: fn() {},
    draw_hud_text: archipelago_hud_text,
    draw_hud_always: archipelago_hud_color_coded,
    on_new_game: fn() {
        if !ARCHIPELAGO_STATE.ap_connected {
            return;
        }
        
        Tas::set_goal_animation_should_play(true); // so it works for minigames :3
        Tas::enable_all_buttons();

        Tas::destroy_cubes(true, true);
        Tas::destroy_platforms(true, 2);
        Tas::destroy_spawners();
        ARCHIPELAGO_STATE.extra_cubes_locs.clear();
        ARCHIPELAGO_STATE.extra_cubes_int_ids.clear();
        ARCHIPELAGO_STATE.block_beat_platforms.clear();
        Tas::stop_block_beat_timer();

        if ARCHIPELAGO_STATE.gamemode == 4 {
            ARCHIPELAGO_STATE.started = 0;
            Tas::set_level(0);
            ARCHIPELAGO_STATE.og_randomizer_index = -1;
        }

        if ARCHIPELAGO_STATE.gamemode == 13 {
            ARCHIPELAGO_STATE.started = 0;
            Tas::set_level(0);
            ARCHIPELAGO_STATE.rando_mountain_index = -1;
        }

        
        if ARCHIPELAGO_STATE.gamemode == 0 {
            Tas::reset_cubes(true, true);
            spawn_extra_cubes();
        }
        if ARCHIPELAGO_STATE.gamemode == 22 {
            Tas::reset_cubes(true, true);
            Tas::hide_all_objects(true, true, true, true, true, true, true);
            Tas::dehide_objects(List::of(ElementIndex { 
                cluster_index: 0,
                element_type: ElementType::Platform,
                element_index: 1,
            }));
        } else {
            Tas::hide_all_objects(false, true, true, true, true, true, true);
        }

        Tas::abilities_set_swim(true);
        // log("[AP] on_new_game called");
        ARCHIPELAGO_STATE.started = 1;
        ARCHIPELAGO_STATE.triggered_clusters.clear();

        ARCHIPELAGO_STATE.og_randomizer_index = -1;
        ARCHIPELAGO_STATE.rando_mountain_index = -1;

        ARCHIPELAGO_STATE.climb_current_height = 0.0;
        ARCHIPELAGO_STATE.clique_fillers_collected = 0;

        update_block_brawl_in_logic_counts();
        update_block_blub_in_logic_counts();

        ARCHIPELAGO_STATE.multiplayer_info = Map::new();
        
        Tas::restart_bounces(5.);
    },
    on_level_change: ap_on_level_change_function,
    on_buttons_change: fn(old: int, new: int) {
        // log(f"[AP] # buttons changed: {old} -> {new}");
    },
    on_cubes_change: fn(old: int, new: int) {
        // log(f"[AP] # cubes changed: {old} -> {new}");
    },
    on_platforms_change: fn(old: int, new: int) {
        // log(f"[AP] # platforms changed: {old} -> {new}");
    },
    on_reset: fn(old: int, new: int) {},
    on_element_pressed: fn(index: ElementIndex) {
        // ap_log(List::of(ColorfulText { text: f"Pressed {index.element_type} {index.element_index+1} in cluster {index.cluster_index+1}", color: AP_COLOR_GREEN }));
        // ap_log_1(f"Pressed {index.element_type} {index.element_index+1} in cluster {index.cluster_index+1}");

        if ARCHIPELAGO_STATE.started == 0 {
            return;
        }
        if ARCHIPELAGO_STATE.started == 1 {
            archipelago_start();
            // log("Archipelago started!");
            // no return on purpose to allow first press to count
        }     

        if ARCHIPELAGO_STATE.gamemode == 16 {
            if index.element_type == ElementType::Cube {
                archipelago_send_check(10130000);
            }   
        }

        if ARCHIPELAGO_STATE.gamemode == 17 {
            if index.element_type == ElementType::Cube {
                if index.element_index == ARCHIPELAGO_STATE.clique_item_id {
                    archipelago_send_check(10130002);
                }else{
                    archipelago_send_check(10130003 + ARCHIPELAGO_STATE.clique_fillers_collected);
                    ARCHIPELAGO_STATE.clique_fillers_collected += 1;
                }
            }
            if index.element_type == ElementType::Button {
                archipelago_send_check(10130001);
                if !ARCHIPELAGO_STATE.has_goaled {
                    ARCHIPELAGO_STATE.has_goaled = true;
                    Tas::trigger_goal_animation();
                }
            }
            return;
        }
        
        if index.cluster_index == 9999 {
            got_cube_block_brawl(index.element_index);
            got_cube_block_blub(index.element_index);
            got_extra_cube_ap(index.element_index);
            return;
        }
        
        if index.element_type == ElementType::Platform {
            ARCHIPELAGO_STATE.last_platform_c = Option::Some(index.cluster_index + 1);
            ARCHIPELAGO_STATE.last_platform_p = Option::Some(index.element_index + 1);
        }

        if ARCHIPELAGO_STATE.gamemode == 22 {
            //this part is to make more connections!
            //if index.element_type == ElementType::Platform {
            //    archipelago_send_check(11010000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
            //}
            //if index.element_type == ElementType::Pipe {
            //    archipelago_send_check(11030000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
            //}
            //if index.element_type == ElementType::Lift {
            //    archipelago_send_check(11040000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
            //}
            //if index.element_type == ElementType::Springpad {
            //    archipelago_send_check(11050000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
            //}
            //return;
            
            if index.element_type == ElementType::Platform {
                let id = 11010000 + (index.cluster_index + 1) * 100 + index.element_index + 1;
                if !ARCHIPELAGO_STATE.object_rando_triggered.contains(id) {
                    ARCHIPELAGO_STATE.object_rando_triggered.push(id);
                    Tas::archipelago_ds_push(f"RFObjRan_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}", List::new(), id);
                    ARCHIPELAGO_STATE.object_rando_score += 1;
                    archipelago_send_check_OR(10180000 + ARCHIPELAGO_STATE.object_rando_score);
                }
            }
            if index.element_type == ElementType::Cube {
                let id = 11060000 + (index.cluster_index + 1) * 100 + index.element_index + 1;
                if !ARCHIPELAGO_STATE.object_rando_triggered.contains(id) {
                    ARCHIPELAGO_STATE.object_rando_triggered.push(id);
                    Tas::archipelago_ds_push(f"RFObjRan_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}", List::new(), id);
                    ARCHIPELAGO_STATE.object_rando_score += 1;
                    archipelago_send_check_OR(10180000 + ARCHIPELAGO_STATE.object_rando_score);
                    ARCHIPELAGO_STATE.object_rando_score += 1;
                    archipelago_send_check_OR(10180000 + ARCHIPELAGO_STATE.object_rando_score);
                    ARCHIPELAGO_STATE.object_rando_score += 1;
                    archipelago_send_check_OR(10180000 + ARCHIPELAGO_STATE.object_rando_score);
                    ARCHIPELAGO_STATE.object_rando_score += 1;
                    archipelago_send_check_OR(10180000 + ARCHIPELAGO_STATE.object_rando_score);
                    ARCHIPELAGO_STATE.object_rando_score += 1;
                    archipelago_send_check_OR(10180000 + ARCHIPELAGO_STATE.object_rando_score);
                }
            }
        }


        if ARCHIPELAGO_STATE.gamemode == 0 {

            if index.element_type == ElementType::Button {
                ARCHIPELAGO_STATE.self_stepped_on_buttons.push(10000000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
                archipelago_send_check(10000000 + (index.cluster_index + 1) * 100 + index.element_index + 1);

                let mut map = Map::new();
                map.insert(10000101, 10010101);
                map.insert(10000201, 10010203);
                map.insert(10000301, 10010302);
                map.insert(10000401, 10010404);
                map.insert(10000501, 10010501);
                map.insert(10000601, 10010601);
                map.insert(10000701, 10010701);
                map.insert(10000702, 10010702);
                map.insert(10000801, 10010811);
                map.insert(10000901, 10010906);
                map.insert(10001001, 10011001);
                map.insert(10001002, 10011003);
                map.insert(10001101, 10011108);
                map.insert(10001201, 10011201);
                map.insert(10001301, 10011301);
                map.insert(10001401, 10011403);
                map.insert(10001501, 10011502);
                map.insert(10001601, 10011601);
                map.insert(10001701, 10011702);
                map.insert(10001802, 10011802);
                map.insert(10001801, 10011801);
                map.insert(10001901, 10011905);
                map.insert(10002001, 10012007);
                map.insert(10002101, 10012108);
                map.insert(10002201, 10012202);
                map.insert(10002301, 10012303);
                map.insert(10002401, 10012401);
                map.insert(10002501, 10012505);
                map.insert(10002602, 10012612);
                map.insert(10002603, 10012607);
                map.insert(10002601, 10012609);
                map.insert(10002701, 10012708);
                map.insert(10002802, 10012818);
                map.insert(10002801, 10012808);
                map.insert(10002901, 10012904);
                map.insert(10003001, 10013012);
                map.insert(10003101, 10013102);

                let mapped_loc = map.get(10000000 + (index.cluster_index + 1) * 100 + index.element_index + 1);

                if mapped_loc != Option::None {
                    archipelago_send_check(mapped_loc.unwrap());
                }


                if ARCHIPELAGO_STATE.goal_t == "B" {
                    if index.cluster_index == ARCHIPELAGO_STATE.goal_c - 1 && index.element_index == ARCHIPELAGO_STATE.goal_p - 1 && ARCHIPELAGO_STATE.grass >= ARCHIPELAGO_STATE.required_grass {
                        Tas::archipelago_goal();
                        if !ARCHIPELAGO_STATE.has_goaled {
                            let loc = Location { x: 2625., y: -2250., z: 1357. };
                            Tas::set_location(loc);
                            ARCHIPELAGO_STATE.has_goaled = true;
                            Tas::set_screen_percentage(SETTINGS.screen_percentage, SETTINGS.screen_percentage);
                            Tas::set_camera(0,0);
                            Tas::trigger_goal_animation();
                            // Tas::set_outro_text("Thank you ESA!");
                        }
                    }
                }
            }

            if index.element_type == ElementType::Platform {
                // log(f"$Platform {index.cluster_index + 1}-{index.element_index + 1}");
                archipelago_send_check(10010000 + (index.cluster_index + 1) * 100 + index.element_index + 1);

                if ARCHIPELAGO_STATE.goal_t == "P" {
                    if index.cluster_index == ARCHIPELAGO_STATE.goal_c - 1 && index.element_index == ARCHIPELAGO_STATE.goal_p - 1 && ARCHIPELAGO_STATE.grass >= ARCHIPELAGO_STATE.required_grass {
                        Tas::archipelago_goal();
                        if !ARCHIPELAGO_STATE.has_goaled {
                            let loc = Location { x: 2625., y: -2250., z: 1357. };
                            Tas::set_location(loc);
                            ARCHIPELAGO_STATE.has_goaled = true;
                            Tas::set_screen_percentage(SETTINGS.screen_percentage, SETTINGS.screen_percentage);
                            Tas::set_camera(0,0);
                            Tas::trigger_goal_animation();
                            // Tas::set_outro_text("Thank you ESA!");
                        }
                    }
                }
            }

            if index.element_type == ElementType::Springpad {
                let mut map = Map::new();
                map.insert(10002401, 10012405);
                map.insert(10002501, 10012507);
                map.insert(10002502, 10012501);
                map.insert(10002701, 10012704);

                let mapped_loc = map.get(10000000 + (index.cluster_index + 1) * 100 + index.element_index + 1);

                if mapped_loc != Option::None {
                    archipelago_send_check(mapped_loc.unwrap());
                }
            }

            if index.element_type == ElementType::Cube {
                /*
                In Vanilla:
                    Cube 4-1 is on Platform 4-2
                    Cube 7-1 is on Platform 7-3
                    Cube 8-1 is on Platform 8-10
                    Cube 8-2 is on Platform 8-4
                    Cube 9-1 is on Platform 9-8
                    Cube 10-1 is on Platform 10-2
                    Cube 12-1 is on Platform 12-3
                    Cube 13-1 is on Platform 13-3
                    Cube 14-1 is on Platform 14-2
                    Cube 18-1 is on Platform 18-3
                    Cube 21-1 is on Platform 21-5
                    Cube 21-2 is on Platform 21-9
                    Cube 23-1 is on Platform 23-2
                    Cube 27-1 is on Platform 27-1
                    Cube 28-1 is on Platform 28-11
                    Cube 29-1 is on Platform 29-2
                    Cube 29-2 is on Platform 29-9
                    Cube 30-1 is on Platform 30-11

                    @Spineraks this is here so that you can modify the .apworld easier :)
                    @Nielrenned thank you for this <3
                */
                if index.cluster_index == 9999 {
                    // We picked up a non-vanilla cube
                    // log(f"Picked up Spawned Cube (index: {index.element_index})");
                } else {
                    // We picked up a vanilla cube
                    // log(f"Picked up Vanilla Cube {index.cluster_index + 1}-{index.element_index + 1}");
                    archipelago_send_check(10060000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
                }
            }
        }

        if ARCHIPELAGO_STATE.gamemode == 1 {
            // log(f"[AP] Pressed {index.element_type} {index.element_index} in cluster {index.cluster_index}");
            if index.element_type == ElementType::Button {
                // log(f"$Button {index.cluster_index + 1}-{index.element_index + 1}");
                archipelago_send_check(10020000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
                // log(f"Vanilla mode - sending button press {10020000 + (index.cluster_index + 1) * 100 + index.element_index + 1}");
            }
        }

        if ARCHIPELAGO_STATE.gamemode == 2 {
            if index.element_type == ElementType::Button {
                // log(f"$Button {index.cluster_index + 1}-{index.element_index + 1}");
                archipelago_send_check(10040000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
                // log(f"Vanilla mode - sending button press {10040000 + (index.cluster_index + 1) * 100 + index.element_index + 1}");
            }
        }

        if ARCHIPELAGO_STATE.gamemode == 19 || ARCHIPELAGO_STATE.gamemode == 20 {
            if index.element_type == ElementType::Button {
                ARCHIPELAGO_STATE.pressed_defunct_buttons.insert((index.cluster_index + 1) * 10 + index.element_index + 1);
                let mut act = false;
                if index.cluster_index + 1 == 7 {
                    if ARCHIPELAGO_STATE.pressed_defunct_buttons.contains(71) && ARCHIPELAGO_STATE.pressed_defunct_buttons.contains(72) {
                        act = true;
                    }
                } else if index.cluster_index + 1 == 10 {
                    if ARCHIPELAGO_STATE.pressed_defunct_buttons.contains(101) && ARCHIPELAGO_STATE.pressed_defunct_buttons.contains(102) {
                        act = true;
                    }
                } else if index.cluster_index + 1 == 18 {
                    if ARCHIPELAGO_STATE.pressed_defunct_buttons.contains(181) && ARCHIPELAGO_STATE.pressed_defunct_buttons.contains(182) {
                        act = true;
                    }
                } else if index.cluster_index + 1 == 26 {
                    if ARCHIPELAGO_STATE.pressed_defunct_buttons.contains(261) && ARCHIPELAGO_STATE.pressed_defunct_buttons.contains(262) && ARCHIPELAGO_STATE.pressed_defunct_buttons.contains(263) {
                        act = true;
                    }
                } else if index.cluster_index + 1 == 28 {
                    if ARCHIPELAGO_STATE.pressed_defunct_buttons.contains(281) && ARCHIPELAGO_STATE.pressed_defunct_buttons.contains(282) {
                        act = true;
                    }
                } else {
                    act = true;
                }

                if act {
                    let c = index.cluster_index + 1;
                    Tas::archipelago_raise_cluster(c-1); // 0 indexed

                    Tas::disable_button(c-1, 0);
                    if c == 7 || c == 10 || c == 18 || c == 26 || c == 28 {
                        Tas::disable_button(c-1, 1);
                    }
                    if c == 26 {
                        Tas::disable_button(c-1, 2);
                    } 
                    
                    if ARCHIPELAGO_STATE.gamemode == 19 {
                        if c == 16 {
                            Tas::enable_button(1, 0, Color { red: 0., green: 1., blue: 0., alpha: 1. }); // disable until button 16 (15) is hit
                        }
                        if c == 18 {
                            Tas::enable_button(7, 0, Color { red: 0., green: 1., blue: 0., alpha: 1. }); // disable until button 18 (17) is hit
                        }
                        if c == 13 {
                            Tas::enable_button(10, 0, Color { red: 0., green: 1., blue: 0., alpha: 1. }); // disable until button 13 (12) is hit
                        }
                        if c == 22 {
                            Tas::enable_button(19, 0, Color { red: 0., green: 1., blue: 0., alpha: 1. }); // disable until button 22 (21) is hit
                        }

                        if ARCHIPELAGO_STATE.pressed_defunct_buttons.len() == 36 {
                            Tas::enable_button(0, 0, Color { red: 0., green: 1., blue: 1., alpha: 1. }); // disable until button 16 (15) is hit
                        }
                    }

                    if c == 1 {
                        Tas::trigger_goal_animation();
                    }
                }
                if ARCHIPELAGO_STATE.gamemode == 20 {
                    defunct_rando_activate_three();
                }
            }
        }

        if ARCHIPELAGO_STATE.gamemode == 3 {
            if index.element_type == ElementType::Platform {
                let loc_id = 10010000 + (index.cluster_index + 1) * 100 + index.element_index + 1;
                if ARCHIPELAGO_STATE.seeker_platforms.contains(loc_id) && !ARCHIPELAGO_STATE.seeker_extra_pressed.contains(loc_id) {
                    ARCHIPELAGO_STATE.seeker_extra_pressed.push(loc_id);
                    archipelago_send_check(loc_id + 20000);
                }
            }
            if index.element_type == ElementType::Springpad {
                let mut map = Map::new();
                map.insert(10002401, 10012405);
                map.insert(10002501, 10012501);
                map.insert(10002502, 10012507);
                map.insert(10002701, 10012704);

                let res = map.get(10000000 + (index.cluster_index + 1) * 100 + index.element_index + 1);

                if res != Option::None {
                    let loc_id = res.unwrap();
                    if ARCHIPELAGO_STATE.seeker_platforms.contains(loc_id) && !ARCHIPELAGO_STATE.seeker_extra_pressed.contains(loc_id) {
                        ARCHIPELAGO_STATE.seeker_extra_pressed.push(loc_id);
                        archipelago_send_check(loc_id + 20000);
                    }
                }
            }
        }

        if ARCHIPELAGO_STATE.gamemode == 4 {
            if ARCHIPELAGO_STATE.og_randomizer_index == -1 {
                ap_OG_randomizer_change_level();
            }
            if index.element_type == ElementType::Button {
                // log(f"$Button {index.cluster_index + 1}-{index.element_index + 1}");
                archipelago_send_check(10050000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
                // log(f"$Button {index.cluster_index + 1}-{index.element_index + 1}");
                // log(f"Vanilla mode - sending button press {10050000 + (index.cluster_index + 1) * 100 + index.element_index + 1}");
            }
        }

        if ARCHIPELAGO_STATE.gamemode == 13 {
            if ARCHIPELAGO_STATE.rando_mountain_index == -1 {
                ap_rando_mountain_change_level();
            }
            if index.element_type == ElementType::Button {
                // log(f"$Button {index.cluster_index + 1}-{index.element_index + 1}");
                archipelago_send_check(10120000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
                // log(f"$Button {index.cluster_index + 1}-{index.element_index + 1}");
                // log(f"Vanilla mode - sending button press {10120000 + (index.cluster_index + 1) * 100 + index.element_index + 1}");
            }
        }

        if ARCHIPELAGO_STATE.gamemode == 12 {
            if index.element_type == ElementType::Button {
                archipelago_send_check(10110000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
            }
        }
        

        if ARCHIPELAGO_STATE.gamemode == 18 {
            if index.element_type == ElementType::Button {
                archipelago_send_check(10140000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
            }
        }
        if ARCHIPELAGO_STATE.gamemode == 19 {
            if index.element_type == ElementType::Button {
                archipelago_send_check(10150000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
            }
        }
        if ARCHIPELAGO_STATE.gamemode == 20 {
            if index.element_type == ElementType::Button {
                archipelago_send_check(10160000 + (index.cluster_index + 1) * 100 + index.element_index + 1);
            }
        }
        if ARCHIPELAGO_STATE.gamemode == 23 {
            if index.element_type == ElementType::Button {
                let num = (index.cluster_index + 1) * 10 + index.element_index + 1;
                if !ARCHIPELAGO_STATE.memory_of_a_bird_pressed_buttons.contains(num) {
                    if ARCHIPELAGO_STATE.memory_of_a_bird_activated_buttons.contains(num) {
                        ARCHIPELAGO_STATE.score_memory_of_a_bird_minigame += 1;
                        ARCHIPELAGO_STATE.memory_of_a_bird_activated_buttons.remove(num);
                        ARCHIPELAGO_STATE.memory_of_a_bird_pressed_buttons.insert(num);
                        if ARCHIPELAGO_STATE.score_memory_of_a_bird_minigame > 0 {
                            archipelago_send_check(10190000 + ARCHIPELAGO_STATE.score_memory_of_a_bird_minigame);
                        }
                        if ARCHIPELAGO_STATE.score_memory_of_a_bird_minigame == 3 {
                            ARCHIPELAGO_STATE.done_memory_of_a_bird_minigame = true;
                        }
                    } else {
                        ARCHIPELAGO_STATE.score_memory_of_a_bird_minigame -= 20;
                    }
                }
            }
            if index.element_type == ElementType::Platform && ARCHIPELAGO_STATE.started == 2 && ARCHIPELAGO_STATE.memory_of_a_bird_started == 0 {
                for id in ARCHIPELAGO_STATE.possible_memory_of_a_bird_buttons {
                    if ARCHIPELAGO_STATE.memory_of_a_bird_activated_buttons.contains(id) {
                        Tas::enable_button(id / 10 - 1, (id % 10) - 1, Color { red: 1., green: 0., blue: 0., alpha: 1. });
                    }
                }
                Tas::trigger_goal_animation();
                ARCHIPELAGO_STATE.memory_of_a_bird_started = 1;
            } else if index.element_type == ElementType::Platform && ARCHIPELAGO_STATE.started == 2 && ARCHIPELAGO_STATE.memory_of_a_bird_started == 1 {
                ARCHIPELAGO_STATE.memory_of_a_bird_started = 2;
                for id in ARCHIPELAGO_STATE.possible_memory_of_a_bird_buttons {
                    Tas::enable_button(id / 10 - 1, (id % 10) - 1, Color { red: 1., green: 0., blue: 0., alpha: 1. });
                }
                Tas::set_goal_animation_should_play(false);
            }
        }
        if ARCHIPELAGO_STATE.gamemode == 24 {
            let mut id = 0;
            if index.element_type == ElementType::Button {
                id = 11000000 + (index.cluster_index + 1) * 100 + index.element_index + 1;
                if ARCHIPELAGO_STATE.trollfunct_buttons.contains(id) {
                    archipelago_send_check(id - 1000000 + 200000);
                }
            }
            if index.element_type == ElementType::Platform {
                id = 11010000 + (index.cluster_index + 1) * 100 + index.element_index + 1;
            }
            if index.element_type == ElementType::Pipe {
                id = 11030000 + (index.cluster_index + 1) * 100 + index.element_index + 1;
            }
            if index.element_type == ElementType::Lift {
                id = 11040000 + (index.cluster_index + 1) * 100 + index.element_index + 1;
            }
            if index.element_type == ElementType::Springpad {
                id = 11050000 + (index.cluster_index + 1) * 100 + index.element_index + 1;
            }
            if !ARCHIPELAGO_STATE.trollfunct_platforms.contains(id) {
                Tas::hide_objects(List::of(ElementIndex {
                    cluster_index: index.cluster_index,
                    element_type: index.element_type,
                    element_index: index.element_index,
                }));
            }
        }
    },
    on_element_released: fn(index: ElementIndex) {},
    on_key_down: fn(key: KeyCode, is_repeat: bool) {
        //if key.to_small() == KEY_F2.to_small() {
        //    ARCHIPELAGO_STATE.hide_ui = !ARCHIPELAGO_STATE.hide_ui;
        //}

        if key.to_small() == KEY_R.to_small() {
            ARCHIPELAGO_STATE.r_pressed = true;
        }
        if ARCHIPELAGO_STATE.gamemode == 12 || ARCHIPELAGO_STATE.gamemode == 13 {
            if key.to_small() == KEY_E.to_small() {
                Tas::dash(1500.0, SETTINGS.downward_dash_enabled);
            }
        }
        if ARCHIPELAGO_STATE.gamemode == 5 && SETTINGS.block_brawl_dash_instead {
            if key.to_small() == KEY_E.to_small() {
                Tas::dash(1000.0, SETTINGS.downward_dash_enabled);
            }
        }
        if ARCHIPELAGO_STATE.gamemode == 5 {
            if key.to_small() == KEY_T.to_small() {
                SETTINGS.block_brawl_dash_instead = !SETTINGS.block_brawl_dash_instead;
                SETTINGS.store();
                Tas::abilities_set_wall_jump(if SETTINGS.block_brawl_dash_instead { 0 } else { 2 }, false);
            }
        }
        if ARCHIPELAGO_STATE.gamemode == 21 {
            if key.to_small() == KEY_T.to_small() {
                let loc = Tas::get_location(); //x y z
                let rot = Tas::get_rotation(); //yaw pitch, yaw goes 360

                let mut xdiff = loc.x - ARCHIPELAGO_STATE.relocate_x;
                let mut ydiff = loc.y - ARCHIPELAGO_STATE.relocate_y;
                let mut zdiff = loc.z - ARCHIPELAGO_STATE.relocate_z;
                if xdiff < 0.0 { xdiff = -xdiff };
                if ydiff < 0.0 { ydiff = -ydiff };
                if zdiff < 0.0 { zdiff = -zdiff };
                
                let loc_close =
                    xdiff <= 200. &&
                    ydiff <= 200. &&
                    zdiff <= 200.;

                let mut pitchdiff = rot.pitch - ARCHIPELAGO_STATE.relocate_pitch;
                if pitchdiff < 0.0 { pitchdiff = -pitchdiff };
                let pitch_close = pitchdiff <= 20.;

                // Calculate the shortest distance around the 360-degree yaw circle.
                let mut yawdiff = rot.yaw - ARCHIPELAGO_STATE.relocate_yaw;
                if yawdiff < 0.0 { yawdiff = -yawdiff };
                let yaw_close = yawdiff <= 20. || yawdiff >= 340.;

                let rot_close = pitch_close && yaw_close;

                if !loc_close {
                    ap_log_1("Location is not correct :[");
                }
                if !rot_close{
                    ap_log_1("Camera orientation is not correct :(");
                }
                if !loc_close || !rot_close {
                    return;
                }

                if ARCHIPELAGO_STATE.puzzle_number_relocate == 1 {
                    archipelago_send_check(10170001);
                    archipelago_send_check(10171001);
                } else if ARCHIPELAGO_STATE.puzzle_number_relocate == 2 {
                    archipelago_send_check(10170002);
                    archipelago_send_check(10171002);
                } else if ARCHIPELAGO_STATE.puzzle_number_relocate == 3 {
                    archipelago_send_check(10170003);
                    archipelago_send_check(10171003);
                }
                new_relocate_image();
            }
        }
    },
    on_key_down_always: fn(key: KeyCode, is_repeat: bool) {},
    on_key_up: fn(key: KeyCode) {},
    on_key_up_always: fn(key: KeyCode) {
        if key.to_small() == KEY_R.to_small() {
            ARCHIPELAGO_STATE.r_pressed = false;
            ARCHIPELAGO_STATE.r_count = 0;
        }
    },
    on_key_char: fn(c: string) {},
    on_key_char_always: fn(c: string) {},
    on_mouse_move: fn(x: int, y: int) {},
    on_component_enter: fn() {},
    on_component_exit: fn() { Tas::archipelago_disconnect(); },
    on_resolution_change: fn() {},
    on_menu_open: fn() {},
};

fn on_wall_jump_input() {
    if ARCHIPELAGO_STATE.gamemode == 12 || ARCHIPELAGO_STATE.gamemode == 13 {
        Tas::dash(1500.0, SETTINGS.downward_dash_enabled);
    }
    if (ARCHIPELAGO_STATE.gamemode == 5) && SETTINGS.block_brawl_dash_instead {
        Tas::dash(1000.0, SETTINGS.downward_dash_enabled);
    }
    block_brawl_wall_jump_input();
}

static mut ARCHIPELAGO_DISCONNECTED_INFO_COMPONENT = Component {
    id: ARCHIPELAGO_DISCONNECTED_INFO_COMPONENT_ID,
    conflicts_with: List::of(BLOCK_BRAWL_COMPONENT_ID, MAP_EDITOR_COMPONENT_ID, MULTIPLAYER_COMPONENT_ID, NEW_GAME_100_PERCENT_COMPONENT_ID, NEW_GAME_ALL_BUTTONS_COMPONENT_ID, NEW_GAME_NGG_COMPONENT_ID, PRACTICE_COMPONENT_ID, RANDOMIZER_COMPONENT_ID, TAS_COMPONENT_ID, WINDSCREEN_WIPERS_COMPONENT_ID, ARCHIPELAGO_COMPONENT_ID),
    tick_mode: TickMode::DontCare,
    requested_delta_time: Option::None,
    error_message: "",
    on_tick: fn() {},
    on_yield: fn() {},
    draw_hud_text: fn(text: string) -> string { text },
    draw_hud_always: archipelago_disconnected_info_hud,
    on_new_game: fn() {},
    on_level_change: fn(old: int, new: int) {},
    on_buttons_change: fn(old: int, new: int) {},
    on_cubes_change: fn(old: int, new: int) {},
    on_platforms_change: fn(old: int, new: int) {},
    on_reset: fn(old: int, new: int) {},
    on_element_pressed: fn(index: ElementIndex) {},
    on_element_released: fn(index: ElementIndex) {},
    on_key_down: fn(key: KeyCode, is_repeat: bool) {},
    on_key_down_always: fn(key: KeyCode, is_repeat: bool) {},
    on_key_up: fn(key: KeyCode) {},
    on_key_up_always: fn(key: KeyCode) {},
    on_key_char: fn(c: string) {},
    on_key_char_always: fn(c: string) {},
    on_mouse_move: fn(x: int, y: int) {},
    on_component_enter: fn() {},
    on_component_exit: fn() {},
    on_resolution_change: fn() {},
    on_menu_open: fn() {},
};

fn archipelago_disconnected(error_message: string) {
    ap_log_error("DISCONNECTED FROM THE ARCHIPELAGO SERVER");
    remove_component(ARCHIPELAGO_COMPONENT);
    add_component(ARCHIPELAGO_DISCONNECTED_INFO_COMPONENT);
    ARCHIPELAGO_DISCONNECTED_INFO_COMPONENT.error_message = error_message;
    ARCHIPELAGO_STATE.ap_connected = false;
};

fn other_player_should_collide(loc: Location) -> bool {
    if !SETTINGS.other_player_collision_enabled {
        return false;
    }
    let dx = loc.x - MAIN_GAME_SPAWN.x;
    let dy = loc.y - MAIN_GAME_SPAWN.y;
    let dz = loc.z - MAIN_GAME_SPAWN.z;
    dx * dx + dy * dy + dz * dz > SPAWN_NO_COLLISION_RADIUS * SPAWN_NO_COLLISION_RADIUS
}

// only calls into the game when the collision state actually changes
fn update_other_player_collision(player_name: string) {
    let mut data = ARCHIPELAGO_STATE.multiplayer_info.get(player_name).unwrap();
    let collide = other_player_should_collide(data.current_location);
    if collide != data.collision_enabled {
        Tas::set_platform_collision(data.block_id, collide);
        data.collision_enabled = collide;
        ARCHIPELAGO_STATE.multiplayer_info.insert(player_name, data);
    }
}

//input par is a list of strings
fn archipelago_received_bounce(slot: int, player_name: string, timenow: int, milliseconds: int, xs: List<int>, ys: List<int>, zs: List<int>) {
    // ap_log_1(f"{player_name}, {timenow}, {milliseconds}, {xs}, {ys}, {zs}");
    let mut last_location = Location { x: 0., y: 0., z: -1000. };
    let mut current_location = Location { x: xs.get(0).unwrap().to_float(), y: ys.get(0).unwrap().to_float(), z: zs.get(0).unwrap().to_float() };
    let mut block_id = 0;
    let mut collision_enabled = true;
    if ARCHIPELAGO_STATE.multiplayer_info.get(player_name) != Option::None {
        let data = ARCHIPELAGO_STATE.multiplayer_info.get(player_name).unwrap();
        last_location = data.locations.get(data.locations.len() - 1).unwrap();
        current_location = data.current_location;
        collision_enabled = data.collision_enabled;
        // ap_log_1(f"last_location X is {last_location}");
        block_id = data.block_id;
    } else {
        // ap_log_1(f"Received bounce data from {player_name} but no previous data found, spawning new platform");
        block_id = Tas::spawn_platform(Location { 
            x: xs.get(0).unwrap().to_float(), 
            y: ys.get(0).unwrap().to_float(), 
            z: zs.get(0).unwrap().to_float() + OTHER_PLAYER_PLATFORM_Z_OFFSET}, 
            Rotation { pitch: 0., yaw: 0., roll: 0. }, 
            OTHER_PLAYER_PLATFORM_SIZE
        );
        collision_enabled = other_player_should_collide(current_location);
        Tas::set_platform_collision(block_id, collision_enabled);
    }

    // ap_log_1(f"Last location Y for {player_name} is {last_location}, block_id is {block_id}");

    let mut locations = List::new();
    let mut locations2 = List::new();
    locations.push(last_location);
    let mut i = 0;
    while i < xs.len(){
        locations.push(Location { x: xs.get(i).unwrap().to_float(), y: ys.get(i).unwrap().to_float(), z: zs.get(i).unwrap().to_float() });
        i = i+1;
    }
    // ap_log_1(f"Received bounce data fromX {player_name}: ({timenow}, {locations})");

    let mut prev_location = last_location;
    for loc in locations {
        for i in List::of(1., 2., 3., 4., 5.) {
            locations2.push(Location { 
                x: prev_location.x + (loc.x - prev_location.x) * i / 5., 
                y: prev_location.y + (loc.y - prev_location.y) * i / 5., 
                z: prev_location.z + (loc.z - prev_location.z) * i / 5.
            });
        }
        prev_location = loc;
    }
    // ap_log_1(f"Received bounce data fromY {player_name}: ({timenow}, {locations2})");

    ARCHIPELAGO_STATE.multiplayer_info.insert(player_name, MultiplayerData { slot: slot, current_location: current_location, collision_enabled: collision_enabled, time_start: timenow, milliseconds: milliseconds, block_id: block_id, locations: locations2 });

}

fn dehide_objects() {
    let mut counter = 0;
    while counter < ARCHIPELAGO_STATE.object_rando_number_of_unlocks && counter < ARCHIPELAGO_STATE.object_rando_groups.len() {
        for item_id in ARCHIPELAGO_STATE.object_rando_groups.get(counter).unwrap() {
            let mut el_t = ElementType::Cube;
            if item_id > 11060000 {
                el_t = ElementType::Cube;
            } else if item_id > 11050000 {
                el_t = ElementType::Springpad;
            } else if item_id > 11040000 {
                el_t = ElementType::Lift;
            } else if item_id > 11030000 {
                el_t = ElementType::Pipe;
            } else if item_id > 11010000 {
                el_t = ElementType::Platform;
            }
            Tas::dehide_objects(List::of(ElementIndex {
                cluster_index: (item_id % 10000) / 100 - 1,
                element_type: el_t,
                element_index: (item_id % 100) - 1,
            }));
        }
        counter += 1;
    }
}

fn archipelago_process_item(item_id: int, starting_index: int, item_index: int) {

    if item_id == 9999999 {  // Grass
        archipelago_got_grass();
        return;
    }
    // exotic grass names :)
    if item_id >= 9090000 && item_id <= 9099999 {
        archipelago_got_grass();
        return;
    }

    if ARCHIPELAGO_STATE.gamemode == 0 {
        // log(f"Processing received item index {item_id}");
        if item_id == 9999990 {  // Ledge Grab
            // log("Received Ledge Grab!");
            ARCHIPELAGO_STATE.ledge_grab = true;
            Tas::abilities_set_ledge_grab(true);
        }
        if item_id == 9999991 {  // Wall Jump
            // log("Received Wall Jump!");
            ARCHIPELAGO_STATE.wall_jump += 1;
            Tas::abilities_set_wall_jump(ARCHIPELAGO_STATE.wall_jump, true);
        }
        if item_id == 9999992 {  // Swim
            // log("Received Swim!");
            ARCHIPELAGO_STATE.swim = true;
            Tas::abilities_set_swim(true);
        }
        if item_id == 9999993 {  // jump_pads
            // log("Received jump_pads!");
            ARCHIPELAGO_STATE.jump_pads = true;
            Tas::abilities_set_jump_pads(true);
        }
        if item_id == 9999994 {  // Pipes
            // log("Received Pipes!");
            ARCHIPELAGO_STATE.pipes = true;
            Tas::abilities_set_pipes(true);
        }
        if item_id == 9999995 {  // Lifts
            // log("Received Lifts!");
            ARCHIPELAGO_STATE.lifts = true;
            Tas::abilities_set_lifts(true);
        }
        if item_id == 9999997 {  // Goal Known
            ARCHIPELAGO_STATE.goal_known = true;
            if !ARCHIPELAGO_STATE.goal_known_start && ARCHIPELAGO_STATE.goal_t == "B" && ARCHIPELAGO_STATE.grass >= ARCHIPELAGO_STATE.required_grass {
                Tas::enable_button(ARCHIPELAGO_STATE.goal_c-1, ARCHIPELAGO_STATE.goal_p-1, Color { red: 1., green: 1., blue: 0., alpha: 1. });
            }
        }

        if item_id == 9999989 && !ARCHIPELAGO_STATE.red_cubes_bag {  // Red Cubes Bag
            ARCHIPELAGO_STATE.red_cubes_bag = true;
            if ARCHIPELAGO_STATE.gamemode == 0 {
                if ARCHIPELAGO_STATE.cubes_options == 1 {  // red
                    for cube in Tas::get_vanilla_cubes() {
                        Tas::set_cube_collision(cube, true);
                        Tas::set_cube_color(cube, Color { red: 1., green: 0., blue: 0., alpha: 1. });
                    }
                }
                if ARCHIPELAGO_STATE.extra_cubes_options == 1 {
                    for cube in ARCHIPELAGO_STATE.extra_cubes_int_ids {
                        Tas::set_cube_collision(cube, true);
                        Tas::set_cube_color(cube, Color { red: 1., green: 0., blue: 0., alpha: 1. });
                    }
                }
            }
        }
        if item_id == 9999988 && !ARCHIPELAGO_STATE.green_cubes_bag {  // Green Cubes Bag
            ARCHIPELAGO_STATE.green_cubes_bag = true;
            if ARCHIPELAGO_STATE.gamemode == 0 {
                if ARCHIPELAGO_STATE.extra_cubes_options == 2 {
                    for cube in ARCHIPELAGO_STATE.extra_cubes_int_ids {
                        Tas::set_cube_collision(cube, true);
                        Tas::set_cube_color(cube, Color { red: 0., green: 1., blue: 0., alpha: 1. });
                    }
                }
            }
        }
        if item_id == 9999987 && !ARCHIPELAGO_STATE.blue_cubes_bag {  // Blue Cubes Bag
            ARCHIPELAGO_STATE.blue_cubes_bag = true;
        }

        let clusterindex = item_id - 10000000;
        if clusterindex >= 1 && clusterindex < 33 {
            if !ARCHIPELAGO_STATE.triggered_clusters.contains(clusterindex) {
                ARCHIPELAGO_STATE.triggering_clusters.push(clusterindex);
            }
        }
    }
    
    if item_id == 9999901 { // Clique Button
        ARCHIPELAGO_STATE.unlock_clique_button = true;
        if ARCHIPELAGO_STATE.gamemode == 17 && !ARCHIPELAGO_STATE.done_clique_button {
            Tas::enable_button(0, 0, Color { red: 1., green: 1., blue: 0., alpha: 1. });
        }
    }

    if starting_index > 0 {
        if item_id == 9999001{
            Tas::set_fog_enabled(false, SETTINGS.fog_enabled);
        }
        if item_id == 9999002{
            Tas::set_sky_light_enabled(false, SETTINGS.sky_light_enabled);
        }
        if item_id == 9999003{
            Tas::set_time_dilation(0.5, SETTINGS.time_dilation);
        }
        if item_id == 9999004{
            Tas::set_time_dilation(1.5, SETTINGS.time_dilation);
        }
        // if item_index == 9999005{
        //     log("Setting sky time speed from item speed: 7500.");
        //     Tas::set_sky_time_speed(7500., SETTINGS.sky_time_speed);
        // }
        if item_id == 9999006{
            Tas::set_stars_brightness(1000., SETTINGS.day_stars_brightness);
        }
        if item_id == 9999007{
            Tas::set_sun_redness(2., SETTINGS.sun_redness);
            Tas::set_cloud_redness(2., SETTINGS.cloud_redness);
        }
        if item_id == 9999008{
            Tas::set_cloud_speed(200., SETTINGS.cloud_speed);
        }
        if item_id == 9999009{
            Tas::set_screen_percentage(10., SETTINGS.screen_percentage);
        }
        if item_id == 9999010 && !ARCHIPELAGO_STATE.has_goaled {
            Tas::set_gravity(50., SETTINGS.gravity);
        }
        if item_id == 9999011 && !ARCHIPELAGO_STATE.has_goaled {
            Tas::set_camera(1, 0);
        }
    }
}

fn archipelago_tick(time: int) {

    if ARCHIPELAGO_STATE.r_pressed {
        if time - ARCHIPELAGO_STATE.last_r_tick > 300 {
            ARCHIPELAGO_STATE.r_count += 1;
            if ARCHIPELAGO_STATE.r_count >= 10 {
                if ARCHIPELAGO_STATE.gamemode == 5 {
                    Tas::set_location(Location { x: -500., y: -1125., z: 90. }); 
                    Tas::set_rotation(Rotation { pitch: 0., yaw: 90., roll: 0. });
                }
                if ARCHIPELAGO_STATE.gamemode == 10 {
                    Tas::set_location(Location { x: 10000., y: 0., z: 6500. }); 
                    Tas::set_rotation(Rotation { pitch: 0., yaw: 0., roll: 0. });
                }
                if ARCHIPELAGO_STATE.gamemode == 6 {
                    Tas::set_location(Location { x: -500., y: -1125., z: 90. }); 
                    Tas::set_rotation(Rotation { pitch: 0., yaw: 90., roll: 0. });
                }
                if ARCHIPELAGO_STATE.gamemode == 7 {
                    Tas::set_location(Location { x: -500., y: -1125., z: 90. }); 
                    Tas::set_rotation(Rotation { pitch: 0., yaw: 90., roll: 0. });
                }
                if ARCHIPELAGO_STATE.gamemode == 8 {
                    Tas::set_location(Location { x: -500., y: -1125., z: 90. }); 
                    Tas::set_rotation(Rotation { pitch: 0., yaw: 90., roll: 0. });
                }
                if ARCHIPELAGO_STATE.gamemode == 14 {
                    Tas::set_location(Location { x: -500., y: -1125., z: 90. }); 
                    Tas::set_rotation(Rotation { pitch: 0., yaw: 90., roll: 0. });
                }
                if ARCHIPELAGO_STATE.gamemode == 19 {
                    Tas::set_location(Location { x: -500., y: -1125., z: 90. }); 
                    Tas::set_rotation(Rotation { pitch: 0., yaw: 90., roll: 0. });
                }
                if ARCHIPELAGO_STATE.gamemode == 20 {
                    Tas::set_location(Location { x: -500., y: -1125., z: 90. }); 
                    Tas::set_rotation(Rotation { pitch: 0., yaw: 90., roll: 0. });
                }
                if ARCHIPELAGO_STATE.gamemode == 22 {
                    Tas::set_location(Location { x: -500., y: -1125., z: 90. }); 
                    Tas::set_rotation(Rotation { pitch: 0., yaw: 90., roll: 0. });
                }
                ARCHIPELAGO_STATE.r_count = 0;
            }
            ARCHIPELAGO_STATE.last_r_tick = time;
        }
    }



    if time - ARCHIPELAGO_STATE.last_bounce_time > 32 {
        
        for player_name in ARCHIPELAGO_STATE.multiplayer_info.keys() {
            // ap_log_1(f"Processing bounce data for {player_name}");
            let mut data = ARCHIPELAGO_STATE.multiplayer_info.get(player_name).unwrap();
            let time_since_start = time - data.time_start;
            if time_since_start > int::max(OTHER_PLAYER_TIMEOUT_MS, 3 * data.milliseconds) {
                // they left the AP world (or reconnected under a new id)
                Tas::destroy_platform(data.block_id);
                ARCHIPELAGO_STATE.multiplayer_info.remove(player_name);
                continue;
            }
            let index = time_since_start * data.locations.len() / data.milliseconds;
            // ap_log_1(f"Bounce data for {player_name}: time_since_start={time_since_start}, index={index}, locations_len={data.locations.len()}");
            if index < data.locations.len() {
                let loc = data.locations.get(index).unwrap();
                // ap_log_1(f"Setting platform location for {player_name} to {loc} index {index}");
                Tas::set_platform_location(data.block_id, Location{ x: loc.x, y: loc.y, z: loc.z + OTHER_PLAYER_PLATFORM_Z_OFFSET});
                data.current_location = loc;
                ARCHIPELAGO_STATE.multiplayer_info.insert(player_name, data);
                update_other_player_collision(player_name);
            }
        }
        ARCHIPELAGO_STATE.last_bounce_time = time;
    }
    if time - ARCHIPELAGO_STATE.last_tick_time < 400 {
        return;
    }



    if ARCHIPELAGO_STATE.gamemode == 6 || ARCHIPELAGO_STATE.gamemode == 7 || ARCHIPELAGO_STATE.gamemode == 8 || ARCHIPELAGO_STATE.gamemode == 14 {
        if ARCHIPELAGO_STATE.started != 2 {
            return;
        }
        let loc = Tas::get_location();
        let height = loc.z;
        ARCHIPELAGO_STATE.climb_current_height = float::floor(height / 100.0,0);

        let list_of_milestones = List::of(1,2,3,4,5,6,7,8,9,10);
        let list_of_milestone_heights = List::of(10.,20.,30.,40.,50.,60.,70.,80.,90.,100.);

        if ARCHIPELAGO_STATE.gamemode == 6 {
            ARCHIPELAGO_STATE.progress_climb_line_minigame = f"{ARCHIPELAGO_STATE.climb_current_height:3.0}m/100m";
            if ARCHIPELAGO_STATE.climb_current_height > ARCHIPELAGO_STATE.climb_line_highscore {
                for milestone in list_of_milestones {
                    let milestone_height = list_of_milestone_heights.get(milestone - 1).unwrap();
                    if ARCHIPELAGO_STATE.climb_line_highscore < milestone_height && ARCHIPELAGO_STATE.climb_current_height >= milestone_height {
                        archipelago_send_check(10091000 + milestone);
                    }
                }
                ARCHIPELAGO_STATE.climb_line_highscore = ARCHIPELAGO_STATE.climb_current_height;
            }
        } else if ARCHIPELAGO_STATE.gamemode == 7 {
            ARCHIPELAGO_STATE.progress_climb_spiral_minigame = f"{ARCHIPELAGO_STATE.climb_current_height:3.0}m/100m";
            if ARCHIPELAGO_STATE.climb_current_height > ARCHIPELAGO_STATE.climb_spiral_highscore {
                for milestone in list_of_milestones {
                    let milestone_height = list_of_milestone_heights.get(milestone - 1).unwrap();
                    if ARCHIPELAGO_STATE.climb_spiral_highscore < milestone_height && ARCHIPELAGO_STATE.climb_current_height >= milestone_height {
                        archipelago_send_check(10092000 + milestone);
                    }
                }
                ARCHIPELAGO_STATE.climb_spiral_highscore = ARCHIPELAGO_STATE.climb_current_height;
            }
        } else if ARCHIPELAGO_STATE.gamemode == 8 {
            ARCHIPELAGO_STATE.progress_climb_chaos_minigame = f"{ARCHIPELAGO_STATE.climb_current_height:3.0}m/100m";
            if ARCHIPELAGO_STATE.climb_current_height > ARCHIPELAGO_STATE.climb_chaos_highscore {
                for milestone in list_of_milestones {
                    let milestone_height = list_of_milestone_heights.get(milestone - 1).unwrap();
                    if ARCHIPELAGO_STATE.climb_chaos_highscore < milestone_height && ARCHIPELAGO_STATE.climb_current_height >= milestone_height {
                        archipelago_send_check(10093000 + milestone);
                    }
                }
                ARCHIPELAGO_STATE.climb_chaos_highscore = ARCHIPELAGO_STATE.climb_current_height;
            }
        } else if ARCHIPELAGO_STATE.gamemode == 14 {
            ARCHIPELAGO_STATE.progress_climb_narrow_minigame = f"{ARCHIPELAGO_STATE.climb_current_height:3.0}m/100m";
            if ARCHIPELAGO_STATE.climb_current_height > ARCHIPELAGO_STATE.climb_narrow_highscore {
                for milestone in list_of_milestones {
                    let milestone_height = list_of_milestone_heights.get(milestone - 1).unwrap();
                    if ARCHIPELAGO_STATE.climb_narrow_highscore < milestone_height && ARCHIPELAGO_STATE.climb_current_height >= milestone_height {
                        archipelago_send_check(10094000 + milestone);
                    }
                }
                ARCHIPELAGO_STATE.climb_narrow_highscore = ARCHIPELAGO_STATE.climb_current_height;
            }
        }
        return;
    }
    if ARCHIPELAGO_STATE.triggering_clusters.len() == 0 {
        return;
    }
    
    ARCHIPELAGO_STATE.last_tick_time = time;

    let c = ARCHIPELAGO_STATE.triggering_clusters.get(0).unwrap();
    ARCHIPELAGO_STATE.triggering_clusters.remove(0);
    
    if c > 1 {
        Tas::archipelago_raise_cluster(c - 1); // 0-indexed clusters;
    }



    if ARCHIPELAGO_STATE.gamemode == 0 {
        Tas::enable_button(c-1, 0, Color { red: 1., green: 0., blue: 0., alpha: 1. });
        if c == 7 || c == 10 || c == 18 || c == 26 || c == 28 {
            Tas::enable_button(c-1, 1, Color { red: 1., green: 0., blue: 0., alpha: 1. });
        }
        if c == 26 {
            Tas::enable_button(c-1, 2, Color { red: 1., green: 0., blue: 0., alpha: 1. });
        }  

        archipelago_activate_stepped_on_buttons(c);

        // no need to check platform because we're triggering the cluster
        if c == ARCHIPELAGO_STATE.goal_c && ARCHIPELAGO_STATE.goal_t == "B" {
            if ARCHIPELAGO_STATE.goal_known{
                Tas::enable_button(ARCHIPELAGO_STATE.goal_c-1, ARCHIPELAGO_STATE.goal_p-1, Color { red: 1., green: 1., blue: 0., alpha: 1. });
            }
        }
    } else {
        Tas::disable_all_buttons();
    }

    if !ARCHIPELAGO_STATE.triggered_clusters.contains(c) {
        ARCHIPELAGO_STATE.triggered_clusters.push(c);
    }
}

// triggers cluster clusterindex
fn archipelago_received_item(index: int, item_id: int, starting_index: int) {
    // log(f"Received item index {item_id} (cluster index {index})");
    if index <= ARCHIPELAGO_STATE.highest_index_received {
        // log(f"Ignoring duplicate or out-of-order item index {index} (highest received: {ARCHIPELAGO_STATE.highest_index_received})");
        return;
    }else{
        if item_id < 10000000 {
            ARCHIPELAGO_STATE.highest_index_received = index;
        }
    }

    if item_id == 9999980 {  // Vanilla Minigame
        ARCHIPELAGO_STATE.unlock_vanilla_minigame = true;
        return;
    }
    if item_id == 9999970 {  // Seeker Minigame
        ARCHIPELAGO_STATE.unlock_seeker_minigame = true;
        return;
    }
    if item_id == 9999960 {  // Button Galore Minigame
        ARCHIPELAGO_STATE.unlock_button_galore_minigame = true;
        return;
    }
    if item_id == 9999950 {  // OG Randomizer Minigame
        ARCHIPELAGO_STATE.unlock_OG_randomizer = true;
        return;
    }
    if item_id == 9999941 {
        ARCHIPELAGO_STATE.unlock_block_brawl = true;
        ARCHIPELAGO_STATE.unlock_block_brawl_reds = true;
        update_block_brawl_in_logic_counts();
        return;
    }
    if item_id == 9999942 {
        ARCHIPELAGO_STATE.unlock_block_brawl = true;
        ARCHIPELAGO_STATE.unlock_block_brawl_blues = true;
        update_block_brawl_in_logic_counts();
        return;
    }
    if item_id == 9999943 {
        ARCHIPELAGO_STATE.unlock_block_brawl = true;
        ARCHIPELAGO_STATE.unlock_block_brawl_greens = true;
        update_block_brawl_in_logic_counts();
        return;
    }
    if item_id == 9999944 {
        ARCHIPELAGO_STATE.unlock_block_brawl = true;
        ARCHIPELAGO_STATE.unlock_block_brawl_yellows = true;
        update_block_brawl_in_logic_counts();
        return;
    }
    if item_id == 9999931 {  // Climb Line Minigame
        ARCHIPELAGO_STATE.unlock_climb_line = true;
        return;
    }
    if item_id == 9999932 {  // Climb Spiral Minigame
        ARCHIPELAGO_STATE.unlock_climb_spiral = true;
        return;
    }
    if item_id == 9999933 {  // Climb Chaos Minigame
        ARCHIPELAGO_STATE.unlock_climb_chaos = true;
        return;
    }
    if item_id == 9999934 {  // Climb Narrow Minigame
        ARCHIPELAGO_STATE.unlock_climb_narrow = true;
        return;
    }
    if item_id == 9999921 {
        ARCHIPELAGO_STATE.unlock_block_blub = true;
        ARCHIPELAGO_STATE.unlock_block_blub_reds = true;
        update_block_blub_in_logic_counts();
        return;
    }
    if item_id == 9999922 {
        ARCHIPELAGO_STATE.unlock_block_blub = true;
        ARCHIPELAGO_STATE.unlock_block_blub_blues = true;
        update_block_blub_in_logic_counts();
        return;
    }
    if item_id == 9999923 {
        ARCHIPELAGO_STATE.unlock_block_blub = true;
        ARCHIPELAGO_STATE.unlock_block_blub_greens = true;
        update_block_blub_in_logic_counts();
        return;
    }
    if item_id == 9999924 {
        ARCHIPELAGO_STATE.unlock_block_blub = true;
        ARCHIPELAGO_STATE.unlock_block_blub_yellows = true;
        update_block_blub_in_logic_counts();
        return;
    }
    if item_id == 9999910 {  // Refunct Mountain Minigame
        ARCHIPELAGO_STATE.unlock_refunct_mountain_minigame = true;
        return;
    }
    if item_id == 9999911 {  // Rando Mountain Minigame
        ARCHIPELAGO_STATE.unlock_rando_mountain_minigame = true;
        return;
    }

    if item_id == 9999900 { // Funny Bridge Game Minigame
        ARCHIPELAGO_STATE.unlock_funny_bridge_game_minigame = true;
        return;
    }

    if item_id == 9999890 {  // Custom Minigame
        ARCHIPELAGO_STATE.unlock_custom_minigame = true;
        return;
    }

    if item_id == 9999880 {  // Defunct Minigame
        ARCHIPELAGO_STATE.unlock_defunct_minigame = true;
        return;
    }

    if item_id == 9999870 {  // Defunct Rando Minigame
        ARCHIPELAGO_STATE.unlock_defunct_rando_minigame = true;
        return;
    }
    if item_id == 9999860 {  // Relocate Minigame
        ARCHIPELAGO_STATE.unlock_relocate_minigame = true;
        return;
    }
    if item_id == 9999850 {
        ARCHIPELAGO_STATE.object_rando_number_of_unlocks += 1;
        if ARCHIPELAGO_STATE.object_rando_number_of_unlocks - 1 >= ARCHIPELAGO_STATE.object_rando_thresholds.len() {
            ARCHIPELAGO_STATE.object_rando_score_in_logic = ARCHIPELAGO_STATE.object_rando_max;
        } else {
            ARCHIPELAGO_STATE.object_rando_score_in_logic = ARCHIPELAGO_STATE.object_rando_thresholds.get(ARCHIPELAGO_STATE.object_rando_number_of_unlocks-1).unwrap();
        }
        if ARCHIPELAGO_STATE.started == 2 && ARCHIPELAGO_STATE.gamemode == 22 {
            dehide_objects();
        }
    }
    if item_id == 9999840 {  // Memory of a Bird Minigame
        ARCHIPELAGO_STATE.unlock_memory_of_a_bird_minigame = true;
        return;
    }
    if item_id == 9999830 {  // Trollfunct Minigame
        ARCHIPELAGO_STATE.unlock_trollfunct_minigame = true;
        return;
    }

    ARCHIPELAGO_STATE.received_items.push(item_id);
    if ARCHIPELAGO_STATE.started < 2 {
        return;
    }
    archipelago_process_item(item_id, starting_index, index);
}

fn update_block_brawl_in_logic_counts(){
    if ARCHIPELAGO_STATE.done_block_brawl_minigame {
        return;
    }
    let mut number_of_colors = 0;
    if ARCHIPELAGO_STATE.unlock_block_brawl_reds {
        number_of_colors += 1;
    }
    if ARCHIPELAGO_STATE.unlock_block_brawl_blues {
        number_of_colors += 1;
    }
    if ARCHIPELAGO_STATE.unlock_block_brawl_greens {
        number_of_colors += 1;
    }
    if ARCHIPELAGO_STATE.unlock_block_brawl_yellows {
        number_of_colors += 1;
    }
    let scores_in_logic = List::of(0,15,30,60,120);
    ARCHIPELAGO_STATE.in_logic_block_brawl_reds = 0;
    ARCHIPELAGO_STATE.in_logic_block_brawl_blues = 0;
    ARCHIPELAGO_STATE.in_logic_block_brawl_greens = 0;
    ARCHIPELAGO_STATE.in_logic_block_brawl_yellows = 0;
    if ARCHIPELAGO_STATE.unlock_block_brawl_reds {
        ARCHIPELAGO_STATE.in_logic_block_brawl_reds = scores_in_logic.get(number_of_colors).unwrap();
    }
    if ARCHIPELAGO_STATE.unlock_block_brawl_blues {
        ARCHIPELAGO_STATE.in_logic_block_brawl_blues = scores_in_logic.get(number_of_colors).unwrap();
    }
    if ARCHIPELAGO_STATE.unlock_block_brawl_greens {
        ARCHIPELAGO_STATE.in_logic_block_brawl_greens = scores_in_logic.get(number_of_colors).unwrap();
    }
    if ARCHIPELAGO_STATE.unlock_block_brawl_yellows {
        ARCHIPELAGO_STATE.in_logic_block_brawl_yellows = scores_in_logic.get(number_of_colors).unwrap();
    }

    let block_brawl_locations = List::of( 
        10071001,10071003,10071006,10071010,10071015,10071018,10071021,10071024,10071027,10071030,10071036,10071042,10071048,10071054,10071060,10071072,10071084,10071096,10071108,10071120,
        10072001,10072003,10072006,10072010,10072015,10072018,10072021,10072024,10072027,10072030,10072036,10072042,10072048,10072054,10072060,10072072,10072084,10072096,10072108,10072120,
        10073001,10073003,10073006,10073010,10073015,10073018,10073021,10073024,10073027,10073030,10073036,10073042,10073048,10073054,10073060,10073072,10073084,10073096,10073108,10073120,
        10074001,10074003,10074006,10074010,10074015,10074018,10074021,10074024,10074027,10074030,10074036,10074042,10074048,10074054,10074060,10074072,10074084,10074096,10074108,10074120,
    );
    let mut block_brawl_locations_in_logic = List::new();

    let mut ncolors = 0;
    if ARCHIPELAGO_STATE.unlock_block_brawl_reds {
        ncolors += 1;
    }
    if ARCHIPELAGO_STATE.unlock_block_brawl_blues {
        ncolors += 1;
    }
    if ARCHIPELAGO_STATE.unlock_block_brawl_greens {
        ncolors += 1;
    }
    if ARCHIPELAGO_STATE.unlock_block_brawl_yellows {
        ncolors += 1;
    }
    let check_points = List::of(0,15,30,60,120);
    let max_in_logic = check_points.get(ncolors).unwrap();

    for lid in block_brawl_locations {
        let color = (lid-10070000)/1000;
        let score = lid % 1000;
        if (color == 1 && ARCHIPELAGO_STATE.unlock_block_brawl_reds) ||
              (color == 2 && ARCHIPELAGO_STATE.unlock_block_brawl_blues) ||
              (color == 3 && ARCHIPELAGO_STATE.unlock_block_brawl_greens) ||
              (color == 4 && ARCHIPELAGO_STATE.unlock_block_brawl_yellows) {
                if score <= max_in_logic {
                    block_brawl_locations_in_logic.push(lid);
                }
          }
    }

    let mut number_pressed = 0;
    let mut number_pressed_in_logic = 0;
    for lid in block_brawl_locations {
        if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
            number_pressed += 1;
            if block_brawl_locations_in_logic.contains(lid) {
                number_pressed_in_logic += 1;
            }
        }
    }
    if number_pressed == block_brawl_locations.len() {
        ARCHIPELAGO_STATE.done_block_brawl_minigame = true;
        ap_log(List::of(ColorfulText { text:"Completed Block Brawl Minigame!", color: AP_COLOR_GREEN }));
    }

    ARCHIPELAGO_STATE.block_brawl_check_in_logic = block_brawl_locations_in_logic.len() - number_pressed_in_logic;
}

fn update_block_blub_in_logic_counts(){
    if ARCHIPELAGO_STATE.done_block_blub_minigame {
        return;
    }
    let mut number_of_colors = 0;
    if ARCHIPELAGO_STATE.unlock_block_blub_reds {
        number_of_colors += 1;
    }
    if ARCHIPELAGO_STATE.unlock_block_blub_blues {
        number_of_colors += 1;
    }
    if ARCHIPELAGO_STATE.unlock_block_blub_greens {
        number_of_colors += 1;
    }
    if ARCHIPELAGO_STATE.unlock_block_blub_yellows {
        number_of_colors += 1;
    }
    let scores_in_logic = List::of(0,15,30,60,120);
    ARCHIPELAGO_STATE.in_logic_block_blub_reds = 0;
    ARCHIPELAGO_STATE.in_logic_block_blub_blues = 0;
    ARCHIPELAGO_STATE.in_logic_block_blub_greens = 0;
    ARCHIPELAGO_STATE.in_logic_block_blub_yellows = 0;
    if ARCHIPELAGO_STATE.unlock_block_blub_reds {
        ARCHIPELAGO_STATE.in_logic_block_blub_reds = scores_in_logic.get(number_of_colors).unwrap();
    }
    if ARCHIPELAGO_STATE.unlock_block_blub_blues {
        ARCHIPELAGO_STATE.in_logic_block_blub_blues = scores_in_logic.get(number_of_colors).unwrap();
    }
    if ARCHIPELAGO_STATE.unlock_block_blub_greens {
        ARCHIPELAGO_STATE.in_logic_block_blub_greens = scores_in_logic.get(number_of_colors).unwrap();
    }
    if ARCHIPELAGO_STATE.unlock_block_blub_yellows {
        ARCHIPELAGO_STATE.in_logic_block_blub_yellows = scores_in_logic.get(number_of_colors).unwrap();
    }

    let block_blub_locations = List::of(
        10101003, 10101015, 10101021, 10101030, 10101042, 10101060, 10101084, 10101120,
        10102003, 10102015, 10102021, 10102030, 10102042, 10102060, 10102084, 10102120,
        10103003, 10103015, 10103021, 10103030, 10103042, 10103060, 10103084, 10103120,
        10104003, 10104015, 10104021, 10104030, 10104042, 10104060, 10104084, 10104120,
    );
    let mut block_blub_locations_in_logic = List::new();

    let mut ncolors = 0;
    if ARCHIPELAGO_STATE.unlock_block_blub_reds {
        ncolors += 1;
    }
    if ARCHIPELAGO_STATE.unlock_block_blub_blues {
        ncolors += 1;
    }
    if ARCHIPELAGO_STATE.unlock_block_blub_greens {
        ncolors += 1;
    }
    if ARCHIPELAGO_STATE.unlock_block_blub_yellows {
        ncolors += 1;
    }
    let check_points = List::of(0,15,30,60,120);
    let max_in_logic = check_points.get(ncolors).unwrap();

    for lid in block_blub_locations {
        let color = (lid-10100000)/1000;
        let score = lid % 1000;
        if (color == 1 && ARCHIPELAGO_STATE.unlock_block_blub_reds) ||
              (color == 2 && ARCHIPELAGO_STATE.unlock_block_blub_blues) ||
              (color == 3 && ARCHIPELAGO_STATE.unlock_block_blub_greens) ||
              (color == 4 && ARCHIPELAGO_STATE.unlock_block_blub_yellows) {
                if score <= max_in_logic {
                    block_blub_locations_in_logic.push(lid);
                }
          }
    }

    let mut number_pressed = 0;
    let mut number_pressed_in_logic = 0;
    for lid in block_blub_locations {
        if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
            number_pressed += 1;
            if block_blub_locations_in_logic.contains(lid) {
                number_pressed_in_logic += 1;
            }
        }
    }
    if number_pressed == block_blub_locations.len() {
        ARCHIPELAGO_STATE.done_block_blub_minigame = true;
        ap_log(List::of(ColorfulText { text:"Completed Block Blub Minigame!", color: AP_COLOR_GREEN }));
    }

    ARCHIPELAGO_STATE.block_blub_check_in_logic = block_blub_locations_in_logic.len() - number_pressed_in_logic;
}




fn archipelago_got_grass(){
    ARCHIPELAGO_STATE.grass += 1;
    if ARCHIPELAGO_STATE.grass == ARCHIPELAGO_STATE.required_grass && ARCHIPELAGO_STATE.goal_t == "B" {
        if ARCHIPELAGO_STATE.triggered_clusters.contains(ARCHIPELAGO_STATE.goal_c){
            Tas::enable_button(ARCHIPELAGO_STATE.goal_c-1, ARCHIPELAGO_STATE.goal_p-1, Color { red: 1., green: 1., blue: 0., alpha: 1. });
        }
    }
}

fn archipelago_init(gamemode: int){
    Tas::abilities_set_swim(true);
    if !gamemode == 19 && !gamemode == 20 && !ARCHIPELAGO_STATE.original_map {
        MAP_EDITOR_STATE.map = Tas::original_map();
        Tas::apply_map(MAP_EDITOR_STATE.map);
        ARCHIPELAGO_STATE.original_map = true;
    }
    if ARCHIPELAGO_STATE.gamemode == 21 {
        Tas::set_reticle_width(SETTINGS.reticle_w);
        Tas::set_reticle_height(SETTINGS.reticle_h);
        Tas::set_relocate_image(0, -1.0 - MINIMAP_STATE.alpha);
        MINIMAP_STATE.calculate_minimap_size(MINIMAP_STATE.size);
        if !SETTINGS.minimap_enabled {
            remove_component(MINIMAP_COMPONENT);
        }
    }
    ARCHIPELAGO_STATE.ap_connected = true;
    // log("Archipelago started, waiting for new game");
    ARCHIPELAGO_STATE.started = 0;
    ARCHIPELAGO_STATE.gamemode = gamemode;
    ARCHIPELAGO_STATE.triggering_clusters.clear();

    if gamemode == 2 || gamemode == 11 || gamemode == 21 || gamemode == 22  || gamemode == 23 || gamemode == 24 {
        Tas::set_level(30);
    }

    if gamemode == 21 {
        add_component(MINIMAP_COMPONENT);
        Tas::set_relocate_image(1, -2.0);
        MINIMAP_STATE.calculate_minimap_size(MINIMAP_STATE.size);
    }

    if gamemode == 19 || gamemode == 20 {
        MAP_EDITOR_STATE.map = Tas::load_map_included("defunct");
        Tas::apply_map(MAP_EDITOR_STATE.map);
        ARCHIPELAGO_STATE.original_map = false;
    }
}

fn archipelago_setup_datastorage(){
    // datastorage stuff
    
    // needs a list of keys
    let keys = List::of(
        f"RFBB_r_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",
        f"RFBB_b_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",
        f"RFBB_g_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",
        f"RFBB_y_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",
        f"RFBBL_r_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",
        f"RFBBL_b_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",
        f"RFBBL_g_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",
        f"RFBBL_y_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",
        f"RFObjRan_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",
    );
    Tas::archipelago_ds_set_notify(keys);
    Tas::archipelago_ds_get(keys);
}

fn archipelago_start(){
    ARCHIPELAGO_STATE.grass = 0;

    if ARCHIPELAGO_STATE.gamemode == 0 {
        archipelago_main_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 1 {
        archipelago_vanilla_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 2 {
        archipelago_button_galore_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 3 {
        archipelago_seeker_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 4 {
        archipelago_og_randomizer_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 5 {
        archipelago_block_brawl_start();
    }  
    if ARCHIPELAGO_STATE.gamemode == 6 {
        archipelago_the_climb_start(1);
    }
    if ARCHIPELAGO_STATE.gamemode == 7 {
        archipelago_the_climb_start(2);
    }
    if ARCHIPELAGO_STATE.gamemode == 8 {
        archipelago_the_climb_start(3);
    }
    if ARCHIPELAGO_STATE.gamemode == 9 {
        archipelago_hillside_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 10 {
        archipelago_frogger_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 11 {
        archipelago_block_blub_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 12 {
        archipelago_refunct_mountain_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 13 {
        archipelago_rando_mountain_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 14 {
        archipelago_the_climb_start(4);
    }
    if ARCHIPELAGO_STATE.gamemode == 15 {
        archipelago_block_beat_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 16 {
        archipelago_funny_bridge_game_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 17 {
        archipelago_clique_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 18 {
        archipelago_custom_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 19 {
        archipelago_defunct_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 20 {
        archipelago_defunct_rando_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 21 {
        archipelago_relocate_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 22 {
        archipelago_object_rando_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 23 {
        archipelago_memory_of_a_bird_start();
    }
    if ARCHIPELAGO_STATE.gamemode == 24 {
        archipelago_trollfunct_start();
    }

    let mut i = 0;
    for item in ARCHIPELAGO_STATE.received_items {
        archipelago_process_item(item, 0, i);
        i += 1;
    }
    ARCHIPELAGO_STATE.started = 2;
    Tas::restart_bounces(0.);

}

fn archipelago_main_start(){
    Tas::set_goal_animation_should_play(false);
    ARCHIPELAGO_STATE.wall_jump = 0;
    ARCHIPELAGO_STATE.ledge_grab = false;
    ARCHIPELAGO_STATE.swim = false;
    ARCHIPELAGO_STATE.jump_pads = false;

    ARCHIPELAGO_STATE.triggered_clusters = List::new();
    ARCHIPELAGO_STATE.has_goaled = false;

    Tas::abilities_set_swim(false);
    Tas::abilities_set_wall_jump(0, true);
    Tas::abilities_set_ledge_grab(false);
    Tas::abilities_set_jump_pads(false);
    Tas::abilities_set_pipes(false);
    Tas::abilities_set_lifts(false);

    Tas::set_level(-10000);

    archipelago_activate_stepped_on_platforms(List::of());
    archipelago_collect_collected_cubes();
}

fn archipelago_object_rando_start(){
    Tas::set_goal_animation_should_play(false);
    Tas::abilities_set_swim(false);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    
    archipelago_object_rando_activate_stuff(List::of());

    dehide_objects();
}

fn spawn_extra_cubes(){
    if ARCHIPELAGO_STATE.extra_cubes_options == 9{
        return;
    }
    let cubes_to_spawn_locs = List::of(
        -4562.5,  -875.,  1375.,
        -1985.,  -2262.5,  2090.,
        -5062.5,  -3312.5,  62.5,
        -3237.5,  -3744.,  35.,
        625.,  1625.,  800.,
        1415.,  2625.,  215.,
        6.3806667,  2880.,  965.,
        1250.,  -3750.,  62.5,
        1695.,  4636.,  2000.,
        2187.5,  6375.,  62.5
    );

    let cubes_to_spawn_ids = List::of(
        10080501,
        10080602,
        10080702,
        10080803,
        10081302,
        10081402,
        10081403,
        10081901,
        10082501,
        10082601
    );

    let mut i = 0;
    while i < cubes_to_spawn_ids.len() {
        let x = cubes_to_spawn_locs.get(i*3).unwrap();
        let y = cubes_to_spawn_locs.get(i*3 + 1).unwrap();
        let z = cubes_to_spawn_locs.get(i*3 + 2).unwrap();
        let loc_id = cubes_to_spawn_ids.get(i).unwrap();

        if ARCHIPELAGO_STATE.checked_locations.contains(loc_id) {
            i += 1;
            continue;
        }

        let mut col = Color { red: 1., green: 0., blue: 0., alpha: 1. };
        let mut ready = true;
        if ARCHIPELAGO_STATE.extra_cubes_options == 1 {
            if ARCHIPELAGO_STATE.red_cubes_bag {
                col.red = 1.;
                col.green = 0.;
                col.blue = 0.;
            }else{
                col.red = 0.;
                col.green = 0.;
                col.blue = 0.;
                ready = false;
            }
        }
        if ARCHIPELAGO_STATE.extra_cubes_options == 2 {
            if ARCHIPELAGO_STATE.green_cubes_bag {
                col.red = 0.;
                col.green = 1.;
                col.blue = 0.;
            }else{
                col.red = 0.;
                col.green = 0.;
                col.blue = 0.;
                ready = false;
            }
        }
        let id = Tas::set_cube_scale(Tas::set_cube_color(Tas::spawn_cube(Location { x: x, y: y, z: z - 162.5 }), col), 1.0);
        if !ready {
            Tas::set_cube_collision(id, false);
        }
        ARCHIPELAGO_STATE.extra_cubes_int_ids.push(id);
        ARCHIPELAGO_STATE.extra_cubes_locs.push(loc_id);

        i += 1;
    }

}



fn got_extra_cube_ap(element_index: int){
    let mut found_index = Option::None;
    let mut i = 0;
    for id in ARCHIPELAGO_STATE.extra_cubes_int_ids {
        if id == element_index {
            found_index = Option::Some(i);
            break;
        }
        i += 1;
    }
    match found_index {
        Option::Some(pos) => {
            let loc = ARCHIPELAGO_STATE.extra_cubes_locs.get(pos).unwrap();
            archipelago_send_check(loc);
        },
        Option::None => {}
    }
}

fn archipelago_vanilla_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    collect_all_vanilla_cubes();
}

fn archipelago_custom_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    collect_all_vanilla_cubes();
}

fn archipelago_refunct_mountain_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(0, false);
    Tas::abilities_set_ledge_grab(false);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(false);
    Tas::abilities_set_lifts(false);
    collect_all_vanilla_cubes();
}

fn archipelago_rando_mountain_start(){
    Tas::abilities_set_swim(false);
    ARCHIPELAGO_STATE.rando_mountain_can_swim = false;
    Tas::abilities_set_wall_jump(0, false);
    Tas::abilities_set_ledge_grab(false);
    Tas::abilities_set_jump_pads(false);
    Tas::abilities_set_pipes(false);
    Tas::abilities_set_lifts(false);
    collect_all_vanilla_cubes();
}

fn archipelago_seeker_start(){
    Tas::deactivate_all_buttons();
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    collect_all_vanilla_cubes();

    // for loop
    let list = List::of(2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31);

    for i in list {
        ARCHIPELAGO_STATE.triggering_clusters.push(i);
    }

    let all_platforms = List::of(10010102, 10010103, 10010104, 10010105, 10010106, 10010107, 10010201, 10010202, 10010204, 10010205, 10010206, 10010207, 10010301, 10010303, 10010304, 10010305, 10010306, 10010307, 10010308, 10010309, 10010401, 10010402, 10010403, 10010405, 10010406, 10010407, 10010408, 10010409, 10010502, 10010503, 10010504, 10010505, 10010506, 10010602, 10010603, 10010604, 10010605, 10010703, 10010704, 10010801, 10010802, 10010803, 10010804, 10010805, 10010806, 10010807, 10010808, 10010809, 10010810, 10010901, 10010902, 10010903, 10010904, 10010905, 10010907, 10010908, 10010909, 10010910, 10011002, 10011004, 10011005, 10011006, 10011007, 10011008, 10011009, 10011101, 10011102, 10011103, 10011104, 10011105, 10011106, 10011107, 10011202, 10011203, 10011204, 10011205, 10011302, 10011303, 10011304, 10011401, 10011402, 10011501, 10011503, 10011504, 10011602, 10011603, 10011701, 10011703, 10011704, 10011803, 10011804, 10011805, 10011806, 10011807, 10011808, 10011809, 10011810, 10011811, 10011901, 10011902, 10011903, 10011904, 10012001, 10012002, 10012003, 10012004, 10012005, 10012006, 10012008, 10012009, 10012010, 10012101, 10012102, 10012103, 10012104, 10012105, 10012106, 10012107, 10012109, 10012110, 10012111, 10012112, 10012113, 10012114, 10012115, 10012201, 10012301, 10012302, 10012304, 10012402, 10012403, 10012404, 10012405, 10012406, 10012407, 10012408, 10012409, 10012501, 10012502, 10012503, 10012504, 10012506, 10012507, 10012508, 10012601, 10012602, 10012603, 10012604, 10012605, 10012606, 10012608, 10012610, 10012611, 10012613, 10012614, 10012701, 10012702, 10012703, 10012704, 10012705, 10012706, 10012707, 10012801, 10012802, 10012803, 10012804, 10012805, 10012806, 10012807, 10012809, 10012810, 10012811, 10012812, 10012813, 10012814, 10012815, 10012816, 10012817, 10012819, 10012820, 10012901, 10012902, 10012903, 10012905, 10012906, 10012907, 10012908, 10012909, 10012910, 10012911, 10012912, 10012913, 10012914, 10012915, 10012916, 10012917, 10012918, 10013001, 10013002, 10013003, 10013004, 10013005, 10013006, 10013007, 10013008, 10013009, 10013010, 10013011, 10013013, 10013014, 10013101, 10013103, 10013104, 10013105, 10010101, 10010203, 10010302, 10010404, 10010501, 10010601, 10010701, 10010702, 10010811, 10010906, 10011001, 10011003, 10011108, 10011201, 10011301, 10011403, 10011502, 10011601, 10011702, 10011801, 10011802, 10011905, 10012007, 10012108, 10012202, 10012303, 10012401, 10012505, 10012607, 10012609, 10012612, 10012708, 10012808, 10012818, 10012904, 10013012, 10013102);


    for p in all_platforms {
        if !ARCHIPELAGO_STATE.seeker_platforms.contains(p) {
            let q = p;
            let cluster = (q - 10010000) / 100;
            let plat = (q - 10010000) % 100;
            Tas::trigger_element_by_type(cluster-1, "Platform", plat-1);
        }
    }

    for p in ARCHIPELAGO_STATE.seeker_extra_pressed{
        let q = p;
        let cluster = (q - 10010000) / 100;
        let plat = (q - 10010000) % 100;
        Tas::trigger_element_by_type(cluster-1, "Platform", plat-1);
    }
}

fn archipelago_button_galore_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    collect_all_vanilla_cubes();
}

fn archipelago_trollfunct_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    collect_all_vanilla_cubes();
    Tas::deactivate_all_buttons();
    for button in ARCHIPELAGO_STATE.trollfunct_buttons {
        Tas::set_button_enabled((button - 11000000) / 100 - 1, button % 100 - 1, true);
    }
}

fn archipelago_relocate_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    Tas::reset_cubes(true, true);
    disable_collision_vanilla_cubes();
    Tas::enable_all_buttons_no_col_color(Color {red: 0., green: 0., blue: 0., alpha: 1. });
    Tas::set_reticle_width(20.);
    Tas::set_reticle_height(20.);
    new_relocate_image();
}

fn new_relocate_image(){
    let ans = Tas::set_relocate_image(ARCHIPELAGO_STATE.puzzle_number_relocate, ARCHIPELAGO_STATE.relocate_seed);
    MINIMAP_STATE.calculate_minimap_size(MINIMAP_STATE.size);
    ARCHIPELAGO_STATE.relocate_x = ans.get(0).unwrap();
    ARCHIPELAGO_STATE.relocate_y = ans.get(1).unwrap();
    ARCHIPELAGO_STATE.relocate_z = ans.get(2).unwrap();
    ARCHIPELAGO_STATE.relocate_pitch = ans.get(3).unwrap();
    ARCHIPELAGO_STATE.relocate_yaw = ans.get(4).unwrap();
}

fn archipelago_defunct_start(){
    Tas::set_level(-10000);
    Tas::set_goal_animation_should_play(false);
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    collect_all_vanilla_cubes();
    Tas::activate_all_buttons();
    Tas::enable_button(30, 0, Color { red: 1., green: 0., blue: 0., alpha: 1. });

    Tas::disable_button(0, 0); // disable until the end

    Tas::disable_button(1, 0); // disable until button 16 (15) is hit
    Tas::disable_button(7, 0); // disable until button 18 (17) is hit
    Tas::disable_button(10, 0); // disable until button 13 (12) is hit
    Tas::disable_button(19, 0); // disable until button 22 (21) is hit

    ARCHIPELAGO_STATE.pressed_defunct_buttons = Set::new();
}

fn archipelago_defunct_rando_start(){
    Tas::set_level(-10000);
    Tas::set_goal_animation_should_play(false);
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    collect_all_vanilla_cubes();

    ARCHIPELAGO_STATE.pressed_defunct_buttons = Set::new();
    defunct_rando_activate_three();
}

fn defunct_rando_activate_three(){
    Tas::deactivate_all_buttons();
    let possible_buttons = List::new();
    for i in ARCHIPELAGO_STATE.possible_defunct_buttons {
        if !ARCHIPELAGO_STATE.pressed_defunct_buttons.contains(i) {
            possible_buttons.push(i);
        }
    }
    if possible_buttons.len() < 1 {
        possible_buttons.push(11); // final button
    }

    let three = Tas::get_defunct_rando_sample(possible_buttons, 3);
    for b in three {
        let cluster = b / 10;
        let button = b % 10;
        Tas::enable_button(cluster-1, button-1, Color { red: 1., green: 0., blue: 0., alpha: 1. });
    }

}

fn archipelago_og_randomizer_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    collect_all_vanilla_cubes();
}

fn archipelago_memory_of_a_bird_start(){
    Tas::set_goal_animation_should_play(true);
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    Tas::deactivate_all_buttons();
    collect_all_vanilla_cubes();
    ARCHIPELAGO_STATE.score_memory_of_a_bird_minigame = 0;
    ARCHIPELAGO_STATE.memory_of_a_bird_started = 0;
    ARCHIPELAGO_STATE.memory_of_a_bird_activated_buttons = Set::new();
    ARCHIPELAGO_STATE.memory_of_a_bird_pressed_buttons = Set::new();
    Tas::set_location(Location { x: 2629.0479, y: -2249.6926, z: 1564.3643 });
    let list = Tas::get_rando_sample(ARCHIPELAGO_STATE.possible_memory_of_a_bird_buttons, ARCHIPELAGO_STATE.memory_of_a_bird_number_buttons);
    for l in list {
        ARCHIPELAGO_STATE.memory_of_a_bird_activated_buttons.insert(l);
    }
    Tas::set_time_of_day(200.);
}

fn archipelago_block_brawl_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(if SETTINGS.block_brawl_dash_instead { 0 } else { 2 }, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    Tas::deactivate_all_buttons();
    collect_all_vanilla_cubes();
    ARCHIPELAGO_STATE.block_brawl_cubes_collected = 0;
    ARCHIPELAGO_STATE.block_brawl_cubes_total = 0;

    ARCHIPELAGO_STATE.block_brawl_red_ids.clear();
    ARCHIPELAGO_STATE.block_brawl_blue_ids.clear();
    ARCHIPELAGO_STATE.block_brawl_green_ids.clear();
    ARCHIPELAGO_STATE.block_brawl_yellow_ids.clear();
    ARCHIPELAGO_STATE.block_brawl_cubes_collected = 0;
    ARCHIPELAGO_STATE.score_for_next_block_brawl = 1;


    let mut i = 0;
    if ARCHIPELAGO_STATE.block_brawl_mode % 2 == 0 {
        while i < 200 {
            Tas::spawn_platform_rando_location(3000., 3000., 10., if SETTINGS.rotate_some_minigame_blocks { if i == 0 {1} else if i==1 {2} else {0} } else { 0 });
            i += 1;
        }
    } else if ARCHIPELAGO_STATE.block_brawl_mode % 2 == 1 {
        while i < 200 {
            Tas::spawn_platform_rando_location_crazy(3000., if SETTINGS.rotate_some_minigame_blocks { if i == 0 {1} else if i==1 {2} else {0} } else { 0 });
            i += 1;
        }
    }

    // log(f"Spawning Block Brawl cubes, colors unlocked: {ARCHIPELAGO_STATE.unlock_block_brawl_reds}, {ARCHIPELAGO_STATE.unlock_block_brawl_greens}, {ARCHIPELAGO_STATE.unlock_block_brawl_blues}, {ARCHIPELAGO_STATE.unlock_block_brawl_yellows}");

    let mut j = 0;
    if ARCHIPELAGO_STATE.unlock_block_brawl_reds {
        // log("Spawning Block Brawl Reds");
        while j < 5 {
            let id = Tas::set_cube_color(Tas::set_cube_scale(Tas::spawn_cube_rando_location(3000., 3000., true),2.), Color { red: 1., green: 0., blue: 0., alpha: 1. });
            ARCHIPELAGO_STATE.block_brawl_red_ids.push(id);
            j += 1;
        }
        ARCHIPELAGO_STATE.block_brawl_cubes_total += 5;
    }
    j = 0;
    if ARCHIPELAGO_STATE.unlock_block_brawl_greens {
        // log("Spawning Block Brawl Greens");
        while j < 5 {
            let id = Tas::set_cube_color(Tas::set_cube_scale(Tas::spawn_cube_rando_location(3000., 3000., true),2.), Color { red: 0., green: 1., blue: 0., alpha: 1. });
            ARCHIPELAGO_STATE.block_brawl_green_ids.push(id);
            j += 1;
        }
        ARCHIPELAGO_STATE.block_brawl_cubes_total += 5;
    }
    j = 0;
    if ARCHIPELAGO_STATE.unlock_block_brawl_blues {
        // log("Spawning Block Brawl Blues");
        while j < 5 {
            let id = Tas::set_cube_color(Tas::set_cube_scale(Tas::spawn_cube_rando_location(3000., 3000., true),2.), Color { red: 0., green: 0., blue: 1., alpha: 1. });
            ARCHIPELAGO_STATE.block_brawl_blue_ids.push(id);
            j += 1;
        }
        ARCHIPELAGO_STATE.block_brawl_cubes_total += 5;
    }
    j = 0;
    if ARCHIPELAGO_STATE.unlock_block_brawl_yellows {
        // log("Spawning Block Brawl Yellows");
        while j < 5 {
            let id = Tas::set_cube_color(Tas::set_cube_scale(Tas::spawn_cube_rando_location(3000., 3000., true),2.), Color { red: 1., green: 1., blue: 0., alpha: 1. });
            ARCHIPELAGO_STATE.block_brawl_yellow_ids.push(id);
            j += 1;
        }
        ARCHIPELAGO_STATE.block_brawl_cubes_total += 5;
    }
}

fn got_cube_block_brawl(id: int){
    let score_list_based_on_number_of_cubes = List::of(1,2,3,4,5,8,11,14,17,20,26,32,38,44,50,60,70,80,90,100);
    let score_to_add = score_list_based_on_number_of_cubes.get(ARCHIPELAGO_STATE.block_brawl_cubes_collected).unwrap_or(1);
    
    let check_points = List::of(1,3,6,10,15,18,21,24,27,30,36,42,48,54,60,72,84,96,108,120);
    if ARCHIPELAGO_STATE.block_brawl_red_ids.contains(id) {
        ARCHIPELAGO_STATE.block_brawl_red_ids.remove(id);
        ARCHIPELAGO_STATE.score_block_brawl_reds += score_to_add;
        for cp in check_points {
            if ARCHIPELAGO_STATE.score_block_brawl_reds >= cp {
                Tas::archipelago_send_check(10071000 + cp);
            }
        }
        Tas::archipelago_ds_set_add(f"RFBB_r_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",0, score_to_add);
    }
    if ARCHIPELAGO_STATE.block_brawl_blue_ids.contains(id) {
        ARCHIPELAGO_STATE.block_brawl_blue_ids.remove(id);
        ARCHIPELAGO_STATE.score_block_brawl_blues += score_to_add;
        for cp in check_points {
            if ARCHIPELAGO_STATE.score_block_brawl_blues >= cp {
                Tas::archipelago_send_check(10072000 + cp);
            }
        }
        Tas::archipelago_ds_set_add(f"RFBB_b_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",0, score_to_add);
    }
    if ARCHIPELAGO_STATE.block_brawl_green_ids.contains(id) {
        ARCHIPELAGO_STATE.block_brawl_green_ids.remove(id);
        ARCHIPELAGO_STATE.score_block_brawl_greens += score_to_add;
        for cp in check_points {
            if ARCHIPELAGO_STATE.score_block_brawl_greens >= cp {
                Tas::archipelago_send_check(10073000 + cp);
            }
        }
        Tas::archipelago_ds_set_add(f"RFBB_g_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",0, score_to_add);
    }
    if ARCHIPELAGO_STATE.block_brawl_yellow_ids.contains(id) {
        ARCHIPELAGO_STATE.block_brawl_yellow_ids.remove(id);
        ARCHIPELAGO_STATE.score_block_brawl_yellows += score_to_add;
        for cp in check_points {
            if ARCHIPELAGO_STATE.score_block_brawl_yellows >= cp {
                Tas::archipelago_send_check(10074000 + cp);
            }
        }
        Tas::archipelago_ds_set_add(f"RFBB_y_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",0, score_to_add);
    }
    ARCHIPELAGO_STATE.block_brawl_cubes_collected += 1;
    let next_score = score_list_based_on_number_of_cubes.get(ARCHIPELAGO_STATE.block_brawl_cubes_collected).unwrap_or(1);
    ARCHIPELAGO_STATE.score_for_next_block_brawl = next_score;
}

fn archipelago_block_blub_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    Tas::disable_all_buttons();
    collect_all_vanilla_cubes();

    ARCHIPELAGO_STATE.block_blub_cubes_collected = 0;
    ARCHIPELAGO_STATE.block_blub_cubes_total = 0;

    ARCHIPELAGO_STATE.block_blub_red_ids.clear();
    ARCHIPELAGO_STATE.block_blub_blue_ids.clear();
    ARCHIPELAGO_STATE.block_blub_green_ids.clear();
    ARCHIPELAGO_STATE.block_blub_yellow_ids.clear();
    ARCHIPELAGO_STATE.block_blub_cubes_collected = 0;
    ARCHIPELAGO_STATE.score_for_next_block_blub = 1;


    let mut i = 0;
    while i < 200 {
        Tas::spawn_platform_rando_location_uw(if SETTINGS.rotate_some_minigame_blocks { if i == 0 {1} else if i==1 {2} else {0} } else { 0 });
        i += 1;
    }

    // log(f"Spawning Block Blub cubes, colors unlocked: {ARCHIPELAGO_STATE.unlock_block_blub_reds}, {ARCHIPELAGO_STATE.unlock_block_blub_greens}, {ARCHIPELAGO_STATE.unlock_block_blub_blues}, {ARCHIPELAGO_STATE.unlock_block_blub_yellows}");

    let mut j = 0;
    if ARCHIPELAGO_STATE.unlock_block_blub_reds {
        // log("Spawning Block blub Reds");
        while j < 5 {
            let id = Tas::set_cube_color(Tas::set_cube_scale(Tas::spawn_cube_rando_location_uw(),4.), Color { red: 1., green: 0., blue: 0., alpha: 1. });
            ARCHIPELAGO_STATE.block_blub_red_ids.push(id);
            j += 1;
        }
        ARCHIPELAGO_STATE.block_blub_cubes_total += 5;
    }
    j = 0;
    if ARCHIPELAGO_STATE.unlock_block_blub_greens {
        // log("Spawning Block blub Greens");
        while j < 5 {
            let id = Tas::set_cube_color(Tas::set_cube_scale(Tas::spawn_cube_rando_location_uw(),4.), Color { red: 0., green: 0.9, blue: 0., alpha: 1. });
            ARCHIPELAGO_STATE.block_blub_green_ids.push(id);
            j += 1;
        }
        ARCHIPELAGO_STATE.block_blub_cubes_total += 5;
    }
    j = 0;
    if ARCHIPELAGO_STATE.unlock_block_blub_blues {
        // log("Spawning Block blub Blues");
        while j < 5 {
            let id = Tas::set_cube_color(Tas::set_cube_scale(Tas::spawn_cube_rando_location_uw(),4.), Color { red: 0., green: 0., blue: 1., alpha: 1. });
            ARCHIPELAGO_STATE.block_blub_blue_ids.push(id);
            j += 1;
        }
        ARCHIPELAGO_STATE.block_blub_cubes_total += 5;
    }
    j = 0;
    if ARCHIPELAGO_STATE.unlock_block_blub_yellows {
        // log("Spawning Block blub Yellows");
        while j < 5 {
            let id = Tas::set_cube_color(Tas::set_cube_scale(Tas::spawn_cube_rando_location_uw(),4.), Color { red: 1., green: 1., blue: 0., alpha: 1. });
            ARCHIPELAGO_STATE.block_blub_yellow_ids.push(id);
            j += 1;
        }
        ARCHIPELAGO_STATE.block_blub_cubes_total += 5;
    }

    Tas::spawn_platform(Location { x: -123.742165, y: -832.0598, z: 700. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 0.1, y: 0.1, z: 8. });
}

fn archipelago_block_beat_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    Tas::disable_all_buttons();
    collect_all_vanilla_cubes();

    let startx = -300.;
    let starty = -850.;

    Tas::spawn_platform(
        Location { x: startx, y: starty, z: 0. }, 
        Rotation { pitch: 0., yaw: 0., roll: 0. }, 
        Size3D { x: 1., y: 1., z: 1. }
    );

    let mut counter = 0;
    let ns = List::of(1.0,2.0,3.0,4.0,5.0,6.0,7.0,8.0,9.0,10.0);
    for yy in ns {
        let id = Tas::spawn_platform(
            Location { x: startx, y: yy * 500.0 + starty, z: 0. }, 
            Rotation { pitch: 0., yaw: 0., roll: 0. }, 
            Size3D { x: 1., y: 1., z: 1. }
        );
        ARCHIPELAGO_STATE.block_beat_platforms.push(PlatformBlockBeat{
            id: id,
            offset: counter,
            cycle: 2
        });
        counter = (counter + 1) % 2;
    }

    for xx in ns {
        let id = Tas::spawn_platform(
            Location { x: xx * 500.0 + startx, y: starty, z: 0. }, 
            Rotation { pitch: 0., yaw: 0., roll: 0. }, 
            Size3D { x: 1., y: 1., z: 1. }
        );
        ARCHIPELAGO_STATE.block_beat_platforms.push(PlatformBlockBeat{
            id: id,
            offset: counter,
            cycle: 3
        });
        counter = (counter + 1) % 3;
    }

    let startx2 = 1700.;
    let starty2 = 1150.;

    for a in List::of(1,2,3,4,5,6,7) {
        for b in List::of(1,2,3,4,5,6,7) {
            if (a + b) % 2 == 0 {
                let mut z = 1;
                if a == 1 || a == 7 || b == 1 || b == 7 {
                    z = 1;
                } else if a == 2 || a == 6 || b == 2 || b == 6 {
                    z = 2;
                } else if a == 3 || a == 5 || b == 3 || b == 5 {
                    z = 3;
                } else if a == 4 && b == 4 {
                    z = 4;
                }

                let id = Tas::spawn_platform(
                    Location { x: a.to_float() * 300.0 + startx2, y: b.to_float() * 300.0 + starty2, z: z.to_float() * 200.0 }, 
                    Rotation { pitch: 0., yaw: 0., roll: 0. }, 
                    Size3D { x: 1., y: 1., z: 1. }
                );
                ARCHIPELAGO_STATE.block_beat_platforms.push(PlatformBlockBeat{
                    id: id,
                    offset: z,
                    cycle: 4
                });
            }
        }
    }
    Tas::start_block_beat_timer(ARCHIPELAGO_STATE.block_beat_platforms);
}

fn archipelago_funny_bridge_game_start(){
    Tas::set_location(Location { x: -500., y: -850., z: 90. });
    Tas::set_rotation(Rotation { pitch: 0., yaw: 0., roll: 0. });

    Tas::abilities_set_swim(false);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    Tas::disable_all_buttons();
    collect_all_vanilla_cubes();


    let startx = 250.;
    let starty = -1100.;
    let startz = -150.;
    let hdiv = -500.;
    let vdiv = 625.;
    for i in List::of(0,1,2,3,4) {
        let id1 = Tas::spawn_platform(Location { x: startx + i.to_float() * vdiv, y: starty, z: startz }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1., y: 1., z: 1. });
        let id2 = Tas::spawn_platform(Location { x: startx + i.to_float() * vdiv, y: starty - hdiv, z: startz }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1., y: 1., z: 1. });
        Tas::disable_collision_randomly(id1, id2);
    }

    Tas::spawn_platform(Location { x: startx + 5.0 * vdiv, y: starty - hdiv/2.0, z: startz }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1., y: 1., z: 1. });
    // spawn cube on top:
    Tas::set_cube_scale(
        Tas::set_cube_color(
            Tas::spawn_cube(Location { x: startx + 5.0 * vdiv, y: starty - hdiv/2.0, z: startz + 100.0 }), 
            Color { red: 0.5, green: 0., blue: 0.5, alpha: 1.0 }
        ),
        4.
    );
}

fn archipelago_clique_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    Tas::disable_all_buttons();
    collect_all_vanilla_cubes();

    Tas::set_level(-10000);

    Tas::set_location(Location { x: -1000., y: -2000., z: 600. });
    Tas::set_rotation(Rotation { pitch: 0., yaw: 90., roll: 0. });

    if !ARCHIPELAGO_STATE.got_clique_cube{
        let id = Tas::spawn_cube(Location { x: -1000., y: -1600., z: 500. });
        ARCHIPELAGO_STATE.clique_item_id = id;
    }

    if ARCHIPELAGO_STATE.unlock_clique_button && !ARCHIPELAGO_STATE.done_clique_button {
        Tas::enable_button(0, 0, Color { red: 1., green: 1., blue: 0., alpha: 1. });
    }
}

fn got_cube_block_blub(id: int){
    let score_list_based_on_number_of_cubes = List::of(1,2,3,4,5,8,11,14,17,20,26,32,38,44,50,60,70,80,90,100);
    let score_to_add = score_list_based_on_number_of_cubes.get(ARCHIPELAGO_STATE.block_blub_cubes_collected).unwrap_or(1);
    
    let check_points = List::of(3,15,21,30,42,60,84,120);
    if ARCHIPELAGO_STATE.block_blub_red_ids.contains(id) {
        ARCHIPELAGO_STATE.block_blub_red_ids.remove(id);
        ARCHIPELAGO_STATE.score_block_blub_reds += score_to_add;
        for cp in check_points {
            if ARCHIPELAGO_STATE.score_block_blub_reds >= cp {
                Tas::archipelago_send_check(10101000 + cp);
            }
        }
        Tas::archipelago_ds_set_add(f"RFBBL_r_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",0, score_to_add);
    }
    if ARCHIPELAGO_STATE.block_blub_blue_ids.contains(id) {
        ARCHIPELAGO_STATE.block_blub_blue_ids.remove(id);
        ARCHIPELAGO_STATE.score_block_blub_blues += score_to_add;
        for cp in check_points {
            if ARCHIPELAGO_STATE.score_block_blub_blues >= cp {
                Tas::archipelago_send_check(10102000 + cp);
            }
        }
        Tas::archipelago_ds_set_add(f"RFBBL_b_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",0, score_to_add);
    }
    if ARCHIPELAGO_STATE.block_blub_green_ids.contains(id) {
        ARCHIPELAGO_STATE.block_blub_green_ids.remove(id);
        ARCHIPELAGO_STATE.score_block_blub_greens += score_to_add;
        for cp in check_points {
            if ARCHIPELAGO_STATE.score_block_blub_greens >= cp {
                Tas::archipelago_send_check(10103000 + cp);
            }
        }
        Tas::archipelago_ds_set_add(f"RFBBL_g_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",0, score_to_add);
    }
    if ARCHIPELAGO_STATE.block_blub_yellow_ids.contains(id) {
        ARCHIPELAGO_STATE.block_blub_yellow_ids.remove(id);
        ARCHIPELAGO_STATE.score_block_blub_yellows += score_to_add;
        for cp in check_points {
            if ARCHIPELAGO_STATE.score_block_blub_yellows >= cp {
                Tas::archipelago_send_check(10104000 + cp);
            }
        }
        Tas::archipelago_ds_set_add(f"RFBBL_y_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}",0, score_to_add);
    }
    ARCHIPELAGO_STATE.block_blub_cubes_collected += 1;
    let next_score = score_list_based_on_number_of_cubes.get(ARCHIPELAGO_STATE.block_blub_cubes_collected).unwrap_or(1);
    ARCHIPELAGO_STATE.score_for_next_block_blub = next_score;
}









fn archipelago_frogger_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    collect_all_vanilla_cubes();
    Tas::disable_all_buttons();

    
    // =====================================================
    // FROGGER HUB v5 (CLEAN PASS)
    // Start aligned to:
    // player z = 6500
    // hub z = 5600
    // =====================================================

    // =====================================================
    // PLAYER + HUB
    // =====================================================

    Tas::set_location(Location { x: 10000., y: 0., z: 6500. }); 
    Tas::set_rotation(Rotation { pitch: 0., yaw: 0., roll: 0. });

    Tas::spawn_platform(
        Location { x: 10000., y: 0.0, z: 5600.0 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Size3D { x: 5., y: 4., z: 5. }
    );

    // #####################################################
    // RED (INTRO COURSE)
    // no rotation, readable frogger, 4 cubes
    // #####################################################

    Tas::spawn_platform(Location { x: 10000., y: 700., z: 5600.0 }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1.8, y: 1.8, z: 1.8 });

    // lane 1 (slow)
    Tas::add_platform_spawner(
        240.,
        List::of(List::of(9000., 1200., 5600.), List::of(11000., 1200., 5600.)),
        Size3D { x: 1.3, y: 1.0, z: 1.0 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        4,
        2.2
    );

    Tas::spawn_platform(Location { x: 10000., y: 2000., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1.7, y: 1.7, z: 1.7 });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 10000., y: 2000., z: 5750. }), Color { red: 1., green: 0., blue: 0., alpha: 1. });

    // lane 2 (same direction, faster)
    Tas::add_platform_spawner(
        340.,
        List::of(List::of(9000., 3000., 5600.), List::of(11000., 3000., 5600.)),
        Size3D { x: 1.1, y: 1.0, z: 1.0 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        4,
        1.6
    );

    Tas::spawn_platform(Location { x: 10000., y: 4000., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1.6, y: 1.6, z: 1.6 });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 10000., y: 4000., z: 5750. }), Color { red: 1., green: 0., blue: 0., alpha: 1. });

    // lane 3 (opposite direction)
    Tas::add_platform_spawner(
        380.,
        List::of(List::of(11000., 5000., 5600.), List::of(9000., 5000., 5600.)),
        Size3D { x: 1.0, y: 1.0, z: 1.0 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        4,
        1.4
    );

    Tas::spawn_platform(Location { x: 10000., y: 6000., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1.6, y: 1.6, z: 1.6 });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 10000., y: 6000., z: 5750. }), Color { red: 1., green: 0., blue: 0., alpha: 1. });

    // lane 4 (final simple timing)
    Tas::add_platform_spawner(
        420.,
        List::of(List::of(11000., 7000., 5600.), List::of(9000., 7000., 5600.)),
        Size3D { x: 0.9, y: 1.0, z: 1.0 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        4,
        1.2
    );

    Tas::spawn_platform(Location { x: 10000., y: 8000., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 2.0, y: 2.0, z: 2.0 });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 10000., y: 8000., z: 5750. }), Color { red: 1., green: 0., blue: 0., alpha: 1. });

    // #####################################################
    // BLUE (YAW ONLY)
    // harder frogger with structure
    // #####################################################

    Tas::spawn_platform(Location { x: 10650., y: 0., z: 5600.0 }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1.7, y: 1.7, z: 1.7 });

    // section 1
    Tas::add_platform_spawner(
        300.,
        List::of(List::of(11200., -900., 5600.), List::of(11200., 900., 5600.)),
        Size3D { x: 1.2, y: 1.0, z: 1.0 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 12., roll: 0. },
        4,
        2.0
    );

    Tas::spawn_platform(Location { x: 11800., y: 0., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1.6, y: 1.6, z: 1.6 });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 11800., y: 0., z: 5750. }), Color { red: 0., green: 0., blue: 1., alpha: 1. });

    // section 2 (denser)
    Tas::add_platform_spawner(
        360.,
        List::of(List::of(12400., 1000., 5600.), List::of(12400., -1000., 5600.)),
        Size3D { x: 1.0, y: 1.0, z: 1.0 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 22., roll: 0. },
        4,
        1.6
    );

    Tas::spawn_platform(Location { x: 13000., y: 0., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1.5, y: 1.5, z: 1.5 });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 13000., y: 0., z: 5750. }), Color { red: 0., green: 0., blue: 1., alpha: 1. });

    // section 3 (fast yaw only)
    Tas::add_platform_spawner(
        440.,
        List::of(List::of(13600., -1000., 5600.), List::of(13600., 1000., 5600.)),
        Size3D { x: 0.8, y: 1.0, z: 0.8 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 32., roll: 0. },
        4,
        1.2
    );

    Tas::spawn_platform(Location { x: 14200., y: 0., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1.4, y: 1.4, z: 1.4 });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 14200., y: 0., z: 5750. }), Color { red: 0., green: 0., blue: 1., alpha: 1. });

    // section 4 (final challenge)
    Tas::add_platform_spawner(
        520.,
        List::of(List::of(14800., 1000., 5600.), List::of(14800., -1000., 5600.)),
        Size3D { x: 0.6, y: 1.0, z: 0.6 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 42., roll: 0. },
        4,
        1.0
    );

    Tas::spawn_platform(Location { x: 15400., y: 0., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 2.0, y: 2.0, z: 2.0 });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 15400., y: 0., z: 5750. }), Color { red: 0., green: 0., blue: 1., alpha: 1. });

    // #####################################################
    // GREEN (FAST RIDE)
    // longer + faster + more obstacles + higher lanes
    // #####################################################

    Tas::add_platform_spawner(
        420.,
        List::of(List::of(10000., -200., 5650.), List::of(10000., -12000., 5650.)),
        Size3D { x: 3.0, y: 3.0, z: 1.0 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        4,
        5.5
    );

    // dense obstacle fields (higher Y so they don’t dip under ride platform)

    Tas::add_platform_spawner(
        520.,
        List::of(List::of(8500., -1600., 5900.), List::of(11500., -1600., 5900.)),
        Size3D { x: 0.7, y: 2.4, z: 1.8 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 0., roll: 25. },
        4,
        2.0
    );

    Tas::add_platform_spawner(
        600.,
        List::of(List::of(11500., -2800., 5900.), List::of(8500., -2800., 5900.)),
        Size3D { x: 0.6, y: 1.2, z: 2.0 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 0., roll: 32. },
        4,
        1.2
    );

    Tas::add_platform_spawner(
        680.,
        List::of(List::of(8500., -4200., 5900.), List::of(11500., -4200., 5900.)),
        Size3D { x: 0.5, y: 1.8, z: 2.0 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 0., roll: 38. },
        4,
        1.0
    );

    Tas::add_platform_spawner(
        740.,
        List::of(List::of(11500., -5600., 5900.), List::of(8500., -5600., 5900.)),
        Size3D { x: 0.4, y: 2.2, z: 2.0 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 0., roll: 45. },
        4,
        0.9
    );

    // cubes along ride path
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 10000., y: -2000., z: 5750. }), Color { red: 0., green: 1., blue: 0., alpha: 1. });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 10000., y: -3800., z: 5750. }), Color { red: 0., green: 1., blue: 0., alpha: 1. });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 10000., y: -5400., z: 5750. }), Color { red: 0., green: 1., blue: 0., alpha: 1. });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 10000., y: -7000., z: 5750. }), Color { red: 0., green: 1., blue: 0., alpha: 1. });

    // final platform
    Tas::spawn_platform(Location { x: 10000., y: -12000., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 2.4, y: 2.4, z: 2.4 });

    // #####################################################
    // YELLOW (LONG GAUNTLET)
    // single-axis rotations only
    // more jumps between cubes
    // structured difficulty
    // #####################################################

    Tas::spawn_platform(Location { x: 9350., y: 0., z: 5600.0 }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1.6, y: 1.6, z: 1.6 });

    // cube 1
    Tas::spawn_platform(Location { x: 8200., y: 0., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1.6, y: 1.6, z: 1.6 });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 8200., y: 0., z: 5750. }), Color { red: 1., green: 1., blue: 0., alpha: 1. });

    // pitch lane
    Tas::add_platform_spawner(
        340.,
        List::of(List::of(7500., -900., 5600.), List::of(7500., 900., 5600.)),
        Size3D { x: 1.0, y: 1.0, z: 1.0 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 18., yaw: 0., roll: 0. },
        4,
        1.5
    );

    // cube 2
    Tas::spawn_platform(Location { x: 6800., y: 0., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1.6, y: 1.6, z: 1.6 });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 6800., y: 0., z: 5750. }), Color { red: 1., green: 1., blue: 0., alpha: 1. });

    // roll lane
    Tas::add_platform_spawner(
        220.,
        List::of(List::of(6100., -1000., 5600.), List::of(6100., 1000., 5600.)),
        Size3D { x: 0.5, y: 4.5, z: 0.5 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 0., roll: 45. },
        4,
        3.5
    );

    // cube 3
    Tas::spawn_platform(Location { x: 5200., y: 0., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 1.6, y: 1.6, z: 1.6 });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 5200., y: 0., z: 5750. }), Color { red: 1., green: 1., blue: 0., alpha: 1. });

    // yaw lane
    Tas::add_platform_spawner(
        420.,
        List::of(List::of(4600., -1000., 5600.), List::of(4600., 1000., 5600.)),
        Size3D { x: 0.7, y: 1.0, z: 0.8 },
        Rotation { pitch: 0., yaw: 0., roll: 0. },
        Rotation { pitch: 0., yaw: 28., roll: 0. },
        4,
        1.3
    );

    // cube 4
    Tas::spawn_platform(Location { x: 3800., y: 0., z: 5600. }, Rotation { pitch: 0., yaw: 0., roll: 0. }, Size3D { x: 2.0, y: 2.0, z: 2.0 });
    Tas::set_cube_color(Tas::spawn_cube(Location { x: 3800., y: 0., z: 5750. }), Color { red: 1., green: 1., blue: 0., alpha: 1. });


}

fn archipelago_hillside_start(){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    collect_all_vanilla_cubes();
    Tas::disable_all_buttons();

    // start location, spawn block below it, player in the middle, a platform that is longer x-wise than z-wise
    Tas::set_location(Location { x: 9250., y: 0., z: 6000. }); 
    Tas::set_rotation(Rotation { pitch: 0., yaw: 0., roll: 0. });

    let id1 = Tas::spawn_platform(Location { x: -750.00, y: -1000.00, z: 1000.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 6., y: 8., z: 2. });
    let id2 = Tas::spawn_platform(Location { x: 750.00, y: -1000.00, z: 1250.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 6., y: 8., z: 2. }); 
    Tas::set_platform_movement_path_min_max_speed(id2, 250., 500., List::of(
        List::of(750.00, -2000.00, 1250.00), 
        List::of(750.00, 0.00, 1250.00), 
    ), 3);
    let id3 = Tas::spawn_platform(Location { x: 2250.00, y: -1000.00, z: 1500.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 6., y: 8., z: 2. });
    Tas::set_platform_movement_path_min_max_speed(id3, 250., 500., List::of(
        List::of(2250.00, 0.00, 1500.00), 
        List::of(2250.00, -2000.00, 1500.00), 
    ), 3);
    let id4 = Tas::spawn_platform(Location { x: 3750.00, y: -1000.00, z: 1750.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 6., y: 8., z: 2. });
    Tas::set_platform_movement_path_min_max_speed(id4, 250., 500., List::of(
        List::of(3750.00, -2000.00, 1750.00), 
        List::of(3750.00, 0.00, 1750.00),
    ), 3);
    let id5 = Tas::spawn_platform(Location { x: 5250.00, y: -1000.00, z: 2000.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 6., y: 8., z: 2. });   
    Tas::set_platform_movement_path_min_max_speed(id5, 250., 500., List::of(
        List::of(5250.00, 0.00, 2000.00),
        List::of(5250.00, -2000.00, 2000.00),
    ), 3);
    let id6 = Tas::spawn_platform(Location { x: 6750.00, y: -1000.00, z: 2000.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 6., y: 8., z: 2. });   
    Tas::set_platform_movement_path_min_max_speed(id6, 250., 500., List::of(
        List::of(6750.00, -1000.00, 2000.00),
        List::of(6750.00, -1000.00, 3500.00),
    ), 3);
    let id7 = Tas::spawn_platform(Location { x: 8250.00, y: -1000.00, z: 3000.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 8., y: 8., z: 4. });   
    let id8 = Tas::spawn_platform(Location { x: 10250.00, y: -2000.00, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });  
    Tas::set_platform_movement_path_min_max_speed(id8, 250., 500., List::of(
        List::of(10250.00, -2000.00, 2666.67),
        List::of(10250.00, -2000.00, 4000.00),
    ), 3);
    let id9 = Tas::spawn_platform(Location { x: 10916.67, y: -2000.00, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });  
    Tas::set_platform_movement_path_min_max_speed(id9, 250., 500., List::of(
        List::of(10916.67, -2000.00, 3333.33),
        List::of(10916.67, -1333.33, 3333.33),
    ), 3);
    let id10 = Tas::spawn_platform(Location { x: 11583.33, y: -2000.00, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 }); 
    Tas::set_platform_movement_path_min_max_speed(id10, 250., 500., List::of(
        List::of(11583.33, -2000.00, 3333.33),
        List::of(12250.00, -2000.00, 3333.33),
    ), 3);
    let id11 = Tas::spawn_platform(Location { x: 12916.67, y: -2000.00, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 }); 
    Tas::set_platform_movement_path_min_max_speed(id11, 250., 500., List::of(
        List::of(12916.67, -2000.00, 3333.33),
        List::of(12916.67, -1333.33, 3333.33),
    ), 3);
    let id12 = Tas::spawn_platform(Location { x: 13583.33, y: -2000.00, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 }); 
    Tas::set_platform_movement_path_min_max_speed(id12, 250., 500., List::of(
        List::of(13583.33, -2000.00, 2666.67),
        List::of(13583.33, -2000.00, 4000.00),
    ), 3);
    let id13 = Tas::spawn_platform(Location { x: 10250.00, y: -1333.33, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 }); 
    let id14 = Tas::spawn_platform(Location { x: 11583.33, y: -1333.33, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 }); 
    Tas::set_platform_movement_path_min_max_speed(id14, 250., 500., List::of(
        List::of(11583.33, -1333.33, 3333.33),
        List::of(12250.00, -1333.33, 3333.33),
    ), 3);
    let id15 = Tas::spawn_platform(Location { x: 13583.33, y: -1333.33, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });
    Tas::set_platform_movement_path_min_max_speed(id15, 250., 500., List::of(
        List::of(13583.33, -1333.33, 3333.33),
        List::of(13583.33, -666.67, 3333.33),
    ), 3);
    let id16 = Tas::spawn_platform(Location { x: 10250.00, y: -666.67, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });  
    Tas::set_platform_movement_path_min_max_speed(id16, 250., 500., List::of(
        List::of(10250.00, -666.67, 3333.33),
        List::of(10250.00, -0.00, 3333.33),
    ), 3);
    let id17 = Tas::spawn_platform(Location { x: 10916.67, y: -666.67, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });  
    Tas::set_platform_movement_path_min_max_speed(id17, 250., 500., List::of(
        List::of(10916.67, -666.67, 3333.33),
        List::of(11583.33, -666.67, 3333.33),
    ), 3);
    let id18 = Tas::spawn_platform(Location { x: 12250.00, y: -666.67, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });  
    Tas::set_platform_movement_path_min_max_speed(id18, 250., 500., List::of(
        List::of(12250.00, -666.67, 2666.67),
        List::of(12250.00, -666.67, 4000.00),
    ), 3);
    let id19 = Tas::spawn_platform(Location { x: 10916.67, y: 0.00, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });     
    Tas::set_platform_movement_path_min_max_speed(id19, 250., 500., List::of(
        List::of(10916.67, 0.00, 2666.67),
        List::of(10916.67, 0.00, 4000.00),
    ), 3);
    let id20 = Tas::spawn_platform(Location { x: 11583.33, y: 0.00, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });     
    Tas::set_platform_movement_path_min_max_speed(id20, 250., 500., List::of(
        List::of(11583.33, 0.00, 3333.33),
        List::of(11583.33, 666.67, 3333.33),
    ), 3);
    let id21 = Tas::spawn_platform(Location { x: 12250.00, y: 0.00, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });     
    Tas::set_platform_movement_path_min_max_speed(id21, 250., 500., List::of(
        List::of(12250.00, 0.00, 2666.67),
        List::of(12250.00, 0.00, 4000.00),
    ), 3);
    let id22 = Tas::spawn_platform(Location { x: 12916.67, y: 0.00, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });     
    Tas::set_platform_movement_path_min_max_speed(id22, 250., 500., List::of(
        List::of(12916.67, 0.00, 3333.33),
        List::of(13583.33, 0.00, 3333.33),
    ), 3);
    let id23 = Tas::spawn_platform(Location { x: 10250.00, y: 666.67, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });   
    let id24 = Tas::spawn_platform(Location { x: 12250.00, y: 666.67, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });   
    let id25 = Tas::spawn_platform(Location { x: 12916.67, y: 666.67, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });   
    Tas::set_platform_movement_path_min_max_speed(id25, 250., 500., List::of(
        List::of(12916.67, 666.67, 2666.67),
        List::of(12916.67, 666.67, 4000.00),
    ), 3);
    let id26 = Tas::spawn_platform(Location { x: 10250.00, y: 1333.33, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });  
    Tas::set_platform_movement_path_min_max_speed(id26, 250., 500., List::of(
        List::of(10250.00, 1333.33, 3333.33),
        List::of(10916.67, 1333.33, 3333.33),
    ), 3);
    let id27 = Tas::spawn_platform(Location { x: 11583.33, y: 1333.33, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });  
    Tas::set_platform_movement_path_min_max_speed(id27, 250., 500., List::of(
        List::of(11583.33, 1333.33, 2666.67),
        List::of(11583.33, 1333.33, 4000.00),
    ), 3);
    let id28 = Tas::spawn_platform(Location { x: 12250.00, y: 1333.33, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });  
    Tas::set_platform_movement_path_min_max_speed(id28, 250., 500., List::of(
        List::of(12250.00, 1333.33, 3333.33),
        List::of(12916.67, 1333.33, 3333.33),
    ), 3);
    let id29 = Tas::spawn_platform(Location { x: 13583.33, y: 1333.33, z: 3333.33 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.67, y: 2.67, z: 2.67 });  
    Tas::set_platform_movement_path_min_max_speed(id29, 250., 500., List::of(
        List::of(13583.33, 1333.33, 2666.67),
        List::of(13583.33, 1333.33, 4000.00),
    ), 3);
    let id30 = Tas::spawn_platform(Location { x: 14250.00, y: -1000.00, z: 3750.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 8.00, y: 8.00, z: 1.00 }); 
    let id31 = Tas::spawn_platform(Location { x: 16250.00, y: -375.00, z: 3750.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 40.00, y: 3.00, z: 1.00 }); 
    let id32 = Tas::spawn_platform(Location { x: 17500.00, y: -2375.00, z: 4000.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 8.00, y: 8.00, z: 8.00 }); 
    Tas::set_platform_movement_path_min_max_speed(id32, 250., 500., List::of(
        List::of(17500.00, -2375.00, 4000.00),
        List::of(17500.00, 375.00, 4000.00),
        List::of(17500.00, 375.00, 1750.00),
        List::of(17500.00, -2375.00, 1750.00),
    ), 3);
    let id33 = Tas::spawn_platform(Location { x: 20750.00, y: -2375.00, z: 4000.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 8.00, y: 8.00, z: 8.00 }); 
    Tas::set_platform_movement_path_min_max_speed(id33, 250., 500., List::of(
        List::of(20750.00, -2375.00, 4000.00),
        List::of(20750.00, 375.00, 4000.00),
        List::of(20750.00, 375.00, 1750.00),
        List::of(20750.00, -2375.00, 1750.00),
    ), 3);
    let id34 = Tas::spawn_platform(Location { x: 24000.00, y: -2375.00, z: 4000.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 8.00, y: 8.00, z: 8.00 }); 
    Tas::set_platform_movement_path_min_max_speed(id34, 250., 500., List::of(
        List::of(24000.00, -2375.00, 4000.00),
        List::of(24000.00, 375.00, 4000.00),
        List::of(24000.00, 375.00, 1750.00),
        List::of(24000.00, -2375.00, 1750.00),
    ), 3);
    let id35 = Tas::spawn_platform(Location { x: 24000.00, y: -2375.00, z: 4000.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 8.00, y: 8.00, z: 8.00 }); 
    Tas::set_platform_movement_path_min_max_speed(id35, 250., 500., List::of(
        List::of(24000.00, -2375.00, 4000.00),
        List::of(24000.00, 375.00, 4000.00),
        List::of(24000.00, 375.00, 1750.00),
        List::of(24000.00, -2375.00, 1750.00),
    ), 3);
    let id36 = Tas::spawn_platform(Location { x: 26250.00, y: -1000.00, z: 3750.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 8.00, y: 8.00, z: 1.00 }); 
    let id37 = Tas::spawn_platform(Location { x: 29250.00, y: -250.00, z: 3750.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.00, y: 2.00, z: 1.00 });  
    let id38 = Tas::spawn_platform(Location { x: 30750.00, y: -250.00, z: 3750.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 2.00, y: 2.00, z: 1.00 });  
    let id39 = Tas::spawn_platform(Location { x: 32250.00, y: -750.00, z: 3750.00 }, Rotation {pitch : 0., yaw: 0., roll: 0. }, Size3D { x: 10.00, y: 6.00, z: 1.00 });

}

fn archipelago_the_climb_start(mode: int){
    Tas::abilities_set_swim(true);
    Tas::abilities_set_wall_jump(2, false);
    Tas::abilities_set_ledge_grab(true);
    Tas::abilities_set_jump_pads(true);
    Tas::abilities_set_pipes(true);
    Tas::abilities_set_lifts(true);
    collect_all_vanilla_cubes();
    Tas::disable_all_buttons();
    ARCHIPELAGO_STATE.started = 2;

    let mut i:float = -1.;
    let mut xs = -500.00146;
    let mut ys = -573.4705;
    let mut zs = -250.;
    let mut yaw = 0.;
    let mut first_above = 0;
    while zs < 9900. {
        if zs > 3000. && first_above == 0 {
            first_above = 1;
        }
        if zs > 6000. && first_above == 2 {
            first_above = 3;
        }
        let mut loc = LocationY { x: xs, y: ys, z: zs, yaw: yaw };
        let rota = if SETTINGS.rotate_some_minigame_blocks {
            if first_above == 1 { 1 } else if first_above == 3 { 2 } else { 0 }
        } else {
            0
        };
        if mode == 1 {
            loc = Tas::spawn_platform_rando_location_2(xs, ys, zs, i, rota);
        } else if mode == 2 {
            loc = Tas::spawn_platform_rando_location_3(xs, ys, zs, i, rota);
        } else if mode == 3 {
            loc = Tas::spawn_platform_rando_location_4(xs, ys, zs, i, rota);
        } else {
            loc = Tas::spawn_platform_rando_location_5(xs, ys, zs, yaw, i, rota);
        }
        i += 1.;
        xs = loc.x;
        ys = loc.y;
        zs = loc.z;
        yaw = loc.yaw;
        if first_above == 1 {
            first_above = 2;
        }
        if first_above == 3 {
            first_above = 4;
        }
    }
}

fn ap_on_level_change_function(old: int, new: int) {
    if ARCHIPELAGO_STATE.gamemode == 2 || ARCHIPELAGO_STATE.gamemode == 11 || ARCHIPELAGO_STATE.gamemode == 21 || ARCHIPELAGO_STATE.gamemode == 22 || ARCHIPELAGO_STATE.gamemode == 23 || ARCHIPELAGO_STATE.gamemode == 24 {
        // log(f"[AP] on_level_change: {old} -> {new}");
        Tas::set_level(30);
    }
    if ARCHIPELAGO_STATE.gamemode == 4 && ARCHIPELAGO_STATE.started == 2 {
        ap_OG_randomizer_change_level();
    }
    if ARCHIPELAGO_STATE.gamemode == 13 && ARCHIPELAGO_STATE.started == 2 {
        ap_rando_mountain_change_level();
    }
}

fn ap_OG_randomizer_change_level(){
    // log(f"[AP] OG Randomizer changing level from index {ARCHIPELAGO_STATE.og_randomizer_index}");
    ARCHIPELAGO_STATE.og_randomizer_index += 1;
    if ARCHIPELAGO_STATE.og_randomizer_index < ARCHIPELAGO_STATE.og_randomizer_order.len() {
        let next_level = ARCHIPELAGO_STATE.og_randomizer_order.get(ARCHIPELAGO_STATE.og_randomizer_index).unwrap();
        Tas::set_level(next_level - 2);
    }
}

fn ap_rando_mountain_change_level(){
    // log(f"[AP] Rando Mountain changing level from index {ARCHIPELAGO_STATE.rando_mountain_index}");
    ARCHIPELAGO_STATE.rando_mountain_index += 1;
    if ARCHIPELAGO_STATE.rando_mountain_index < ARCHIPELAGO_STATE.rando_mountain_order.len() {
        if ARCHIPELAGO_STATE.rando_mountain_prev_level == 18 {
            Tas::abilities_set_swim(true);
            ARCHIPELAGO_STATE.rando_mountain_can_swim = true;
        }
        if ARCHIPELAGO_STATE.rando_mountain_prev_prev_prev_level == 18 {
            Tas::abilities_set_swim(false);
            ARCHIPELAGO_STATE.rando_mountain_can_swim = false;
        }
        let next_level = ARCHIPELAGO_STATE.rando_mountain_order.get(ARCHIPELAGO_STATE.rando_mountain_index).unwrap();
        Tas::set_level(next_level - 2);
        ARCHIPELAGO_STATE.rando_mountain_prev_prev_prev_level = ARCHIPELAGO_STATE.rando_mountain_prev_prev_level;
        ARCHIPELAGO_STATE.rando_mountain_prev_prev_level = ARCHIPELAGO_STATE.rando_mountain_prev_level;
        ARCHIPELAGO_STATE.rando_mountain_prev_level = next_level;
    }
}

fn archipelago_checked_location(id: int){
    if ARCHIPELAGO_STATE.checked_locations.contains(id) {
        return;
    }
    ARCHIPELAGO_STATE.checked_locations.push(id);
    if id >= 10000000 && id < 10010000 {
        ARCHIPELAGO_STATE.stepped_on_buttons.push(id);
        if !ARCHIPELAGO_STATE.self_stepped_on_buttons.contains(id) {
            archipelago_activate_stepped_on_one_button(id);
        }
    }
    if id >= 10010000 && id < 10020000 {
        ARCHIPELAGO_STATE.stepped_on_platforms.push(id);
        archipelago_activate_stepped_on_platforms(List::of(id));
    }
    if id >= 10060000 && id < 10070000 {
        ARCHIPELAGO_STATE.collected_cubes.push(id);
        archipelago_collect_one_collected_cube(id);
    }
    if id >= 10080000 && id < 10090000 {
        // no need to add to a list
        archipelago_collect_one_collected_extra_cube(id);
    }

    if id >= 11010000 && id < 11020000 {
        ARCHIPELAGO_STATE.object_rando_triggered.push(id);
        archipelago_object_rando_activate_stuff(List::of(id));
    }
    if id >= 11060000 && id < 11070000 {
        ARCHIPELAGO_STATE.object_rando_triggered.push(id);
        archipelago_object_rando_activate_stuff(List::of(id));
    }
    let vanilla_locations = List::of(10020101, 10020201, 10020301, 10020401, 10020501, 10020601, 10020701, 10020702, 10020801, 10020901, 10021001, 10021002, 10021101, 10021201, 10021301, 10021401, 10021501, 10021601, 10021701, 10021801, 10021802, 10021901, 10022001, 10022101, 10022201, 10022301, 10022401, 10022501, 10022601, 10022602, 10022603, 10022701, 10022801, 10022802, 10022901, 10023001, 10023101);
    if vanilla_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in vanilla_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }
        }
        if number_pressed == vanilla_locations.len() {
            ARCHIPELAGO_STATE.done_vanilla_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Vanilla Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_vanilla_minigame = f"{number_pressed}/{vanilla_locations.len()}";
    }
    if id >= 10030000 && id < 10040000 {
        if !ARCHIPELAGO_STATE.seeker_extra_pressed.contains(id - 20000) {
            ARCHIPELAGO_STATE.seeker_extra_pressed.push(id - 20000);
        }
        if ARCHIPELAGO_STATE.seeker_extra_pressed.len() == 10 {
            ARCHIPELAGO_STATE.done_seeker_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Seeker Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_seeker_minigame = f"{ARCHIPELAGO_STATE.seeker_extra_pressed.len()}/10";
    }
    let button_galore_locations = List::of(10040101, 10040201, 10040301, 10040401, 10040501, 10040601, 10040701, 10040702, 10040801, 10040901, 10041001, 10041002, 10041101, 10041201, 10041301, 10041401, 10041501, 10041601, 10041701, 10041801, 10041802, 10041901, 10042001, 10042101, 10042201, 10042301, 10042401, 10042501, 10042601, 10042602, 10042603, 10042701, 10042801, 10042802, 10042901, 10043001, 10043101);
    if button_galore_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in button_galore_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }else{
                // log(f"Button Galore - still need to press location {lid}");
            }
        }
        if number_pressed == button_galore_locations.len() {
            ARCHIPELAGO_STATE.done_button_galore_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Button Galore Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_button_galore_minigame = f"{number_pressed}/{button_galore_locations.len()}";
    }
    let og_randomizer_locations = List::of(10050101, 10050201, 10050301, 10050401, 10050501, 10050601, 10050701, 10050702, 10050801, 10050901, 10051001, 10051002, 10051101, 10051201, 10051301, 10051401, 10051501, 10051601, 10051701, 10051801, 10051802, 10051901, 10052001, 10052101, 10052201, 10052301, 10052401, 10052501, 10052601, 10052602, 10052603, 10052701, 10052801, 10052802, 10052901, 10053001, 10053101);
    if og_randomizer_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in og_randomizer_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }
        }
        if number_pressed == og_randomizer_locations.len() {
            ARCHIPELAGO_STATE.done_OG_randomizer_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed OG Randomizer Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_OG_randomizer_minigame = f"{number_pressed}/{og_randomizer_locations.len()}";
    }    
    let block_brawl_locations = List::of( 
        10071001,10071003,10071006,10071010,10071015,10071018,10071021,10071024,10071027,10071030,10071036,10071042,10071048,10071054,10071060,10071072,10071084,10071096,10071108,10071120,
        10072001,10072003,10072006,10072010,10072015,10072018,10072021,10072024,10072027,10072030,10072036,10072042,10072048,10072054,10072060,10072072,10072084,10072096,10072108,10072120,
        10073001,10073003,10073006,10073010,10073015,10073018,10073021,10073024,10073027,10073030,10073036,10073042,10073048,10073054,10073060,10073072,10073084,10073096,10073108,10073120,
        10074001,10074003,10074006,10074010,10074015,10074018,10074021,10074024,10074027,10074030,10074036,10074042,10074048,10074054,10074060,10074072,10074084,10074096,10074108,10074120,
    );
    if block_brawl_locations.contains(id) {
        update_block_brawl_in_logic_counts();
    }

    let climb_line_locations = List::of(10091001, 10091002, 10091003, 10091004, 10091005, 10091006, 10091007, 10091008, 10091009, 10091010);
    if climb_line_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in climb_line_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }
        }
        if number_pressed == climb_line_locations.len() {
            ARCHIPELAGO_STATE.done_climb_line_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Climb Line Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_climb_line_minigame = f"{number_pressed*10}m/{climb_line_locations.len()*10}m";
    }

    let climb_spiral_locations = List::of(10092001, 10092002, 10092003, 10092004, 10092005, 10092006, 10092007, 10092008, 10092009, 10092010);
    if climb_spiral_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in climb_spiral_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }
        }
        if number_pressed == climb_spiral_locations.len() {
            ARCHIPELAGO_STATE.done_climb_spiral_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Climb Spiral Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_climb_spiral_minigame = f"{number_pressed*10}m/{climb_spiral_locations.len()*10}m";
    }

    let climb_chaos_locations = List::of(10093001, 10093002, 10093003, 10093004, 10093005, 10093006, 10093007, 10093008, 10093009, 10093010);
    if climb_chaos_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in climb_chaos_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }
        }
        if number_pressed == climb_chaos_locations.len() {
            ARCHIPELAGO_STATE.done_climb_chaos_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Climb Chaos Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_climb_chaos_minigame = f"{number_pressed*10}m/{climb_chaos_locations.len()*10}m";
    }

    let climb_narrow_locations = List::of(10094001, 10094002, 10094003, 10094004, 10094005, 10094006, 10094007, 10094008, 10094009, 10094010);
    if climb_narrow_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in climb_narrow_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }
        }
        if number_pressed == climb_narrow_locations.len() {
            ARCHIPELAGO_STATE.done_climb_narrow_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Climb Narrow Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_climb_narrow_minigame = f"{number_pressed*10}m/{climb_narrow_locations.len()*10}m";
    }
    
    let block_blub_locations = List::of( 
        10101003, 10101015, 10101021, 10101030, 10101042, 10101060, 10101084, 10101120,
        10102003, 10102015, 10102021, 10102030, 10102042, 10102060, 10102084, 10102120,
        10103003, 10103015, 10103021, 10103030, 10103042, 10103060, 10103084, 10103120,
        10104003, 10104015, 10104021, 10104030, 10104042, 10104060, 10104084, 10104120,
    );
    if block_blub_locations.contains(id) {
        update_block_blub_in_logic_counts();
    }
    
    let refunct_mountain_locations = List::of(10110101, 10110201, 10110301, 10110401, 10110501, 10110601, 10110701, 10110702, 10110801, 10110901, 10111001, 10111002, 10111101, 10111201, 10111301, 10111401, 10111501, 10111601, 10111701, 10111801, 10111802, 10111901, 10112001, 10112101, 10112201, 10112301, 10112401, 10112501, 10112601, 10112602, 10112603, 10112701, 10112801, 10112802, 10112901, 10113001, 10113101);
    if refunct_mountain_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in refunct_mountain_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }else{
                // log(f"Refunct Mountain - still need to press location {lid}");
            }
        }
        if number_pressed == refunct_mountain_locations.len() {
            ARCHIPELAGO_STATE.done_refunct_mountain_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Refunct Mountain Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_refunct_mountain_minigame = f"{number_pressed}/{refunct_mountain_locations.len()}";
    }
    
    let rando_mountain_locations = List::of(10120101, 10120201, 10120301, 10120401, 10120501, 10120601, 10120701, 10120702, 10120801, 10120901, 10121001, 10121002, 10121101, 10121201, 10121301, 10121401, 10121501, 10121601, 10121701, 10121801, 10121802, 10121901, 10122001, 10122101, 10122201, 10122301, 10122401, 10122501, 10122601, 10122602, 10122603, 10122701, 10122801, 10122802, 10122901, 10123001, 10123101);
    if rando_mountain_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in rando_mountain_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }else{
                // log(f"Rando Mountain - still need to press location {lid}");
            }
        }
        if number_pressed == rando_mountain_locations.len() {
            ARCHIPELAGO_STATE.done_rando_mountain_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Rando Mountain Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_rando_mountain_minigame = f"{number_pressed}/{rando_mountain_locations.len()}";
    }

    if id == 10130000 {
        ARCHIPELAGO_STATE.done_funny_bridge_game_minigame = true;
    }
    if id == 10130001 {
        ARCHIPELAGO_STATE.done_clique_button = true;
    }
    if id == 10130002 {
        ARCHIPELAGO_STATE.got_clique_cube = true;
    }

    let custom_locations = List::of(10140101, 10140201, 10140301, 10140401, 10140501, 10140601, 10140701, 10140702, 10140801, 10140901, 10141001, 10141002, 10141101, 10141201, 10141301, 10141401, 10141501, 10141601, 10141701, 10141801, 10141802, 10141901, 10142001, 10142101, 10142201, 10142301, 10142401, 10142501, 10142601, 10142602, 10142603, 10142701, 10142801, 10142802, 10142901, 10143001, 10143101);
    if custom_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in custom_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }
        }
        if number_pressed == custom_locations.len() {
            ARCHIPELAGO_STATE.done_custom_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Custom Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_custom_minigame = f"{number_pressed}/{custom_locations.len()}";
    }

    let defunct_locations = List::of(10150101, 10150201, 10150301, 10150401, 10150501, 10150601, 10150701, 10150702, 10150801, 10150901, 10151001, 10151002, 10151101, 10151201, 10151301, 10151401, 10151501, 10151601, 10151701, 10151801, 10151802, 10151901, 10152001, 10152101, 10152201, 10152301, 10152401, 10152501, 10152601, 10152602, 10152603, 10152701, 10152801, 10152802, 10152901, 10153001, 10153101);
    if defunct_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in defunct_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }
        }
        if number_pressed == defunct_locations.len() {
            ARCHIPELAGO_STATE.done_defunct_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Defunct Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_defunct_minigame = f"{number_pressed}/{defunct_locations.len()}";
    }

    let defunct_rando_locations = List::of(10160101, 10160201, 10160301, 10160401, 10160501, 10160601, 10160701, 10160702, 10160801, 10160901, 10161001, 10161002, 10161101, 10161201, 10161301, 10161401, 10161501, 10161601, 10161701, 10161801, 10161802, 10161901, 10162001, 10162101, 10162201, 10162301, 10162401, 10162501, 10162601, 10162602, 10162603, 10162701, 10162801, 10162802, 10162901, 10163001, 10163101);
    if defunct_rando_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in defunct_rando_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }
        }
        if number_pressed == defunct_rando_locations.len() {
            ARCHIPELAGO_STATE.done_defunct_rando_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Defunct Rando Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_defunct_rando_minigame = f"{number_pressed}/{defunct_rando_locations.len()}";
    }
    let relocate_locations = List::of(10170001,10170002,10170003,10171001,10171002,10171003);
    if relocate_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in relocate_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }else{
                // log(f"Relocate - still need to press location {lid}");
            }
        }
        if number_pressed == relocate_locations.len() {
            ARCHIPELAGO_STATE.done_relocate_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Relocate Minigame!", color: AP_COLOR_GREEN }));
        }
        
        if ARCHIPELAGO_STATE.checked_locations.contains(10170001) && ARCHIPELAGO_STATE.checked_locations.contains(10171001) {
            ARCHIPELAGO_STATE.puzzle_number_relocate = 2;
        }
        if ARCHIPELAGO_STATE.checked_locations.contains(10170002) && ARCHIPELAGO_STATE.checked_locations.contains(10171002) {
            ARCHIPELAGO_STATE.puzzle_number_relocate = 3;
        }

        ARCHIPELAGO_STATE.progress_relocate_minigame = f"{number_pressed}/{relocate_locations.len()}";
    }
    if id >= 10180000 && id < 10190000 {
        if ARCHIPELAGO_STATE.object_rando_scores.contains(id - 10180000) {
            ARCHIPELAGO_STATE.object_rando_scores.remove(id - 10180000);
        }    
        if ARCHIPELAGO_STATE.object_rando_scores.len() > 0 {
            ARCHIPELAGO_STATE.object_rando_next_check = f"{ARCHIPELAGO_STATE.object_rando_scores.values().min().unwrap()}";
        }else{
            ARCHIPELAGO_STATE.object_rando_next_check = "-";
            ARCHIPELAGO_STATE.object_rando_done = true;
        }
    }

    let memory_locations = List::of(10190001, 10190002, 10190003);
    if memory_locations.contains(id) {
        let mut number_pressed = 0;
        for lid in memory_locations {
            if ARCHIPELAGO_STATE.checked_locations.contains(lid) {
                number_pressed += 1;
            }
        }
        if number_pressed == memory_locations.len() {
            ARCHIPELAGO_STATE.done_memory_of_a_bird_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Memory of a Bird Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_memory_of_a_bird_minigame = f"{number_pressed}/{memory_locations.len()}";
    }
    if id >= 10200000 && id < 10210000 {  // trollfunct
        if !ARCHIPELAGO_STATE.trollfunct_pressed.contains(id ) {
            ARCHIPELAGO_STATE.trollfunct_pressed.push(id);
        }
        if ARCHIPELAGO_STATE.trollfunct_pressed.len() == 10 {
            ARCHIPELAGO_STATE.done_trollfunct_minigame = true;
            ap_log(List::of(ColorfulText { text:"Completed Trollfunct Minigame!", color: AP_COLOR_GREEN }));
        }
        ARCHIPELAGO_STATE.progress_trollfunct_minigame = f"{ARCHIPELAGO_STATE.trollfunct_pressed.len()}/10";
    }

}





fn archipelago_retrieved(key: string, value: string){
    if key == f"RFBB_r_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}" {
        let v = value.parse_int().unwrap();
        if v > ARCHIPELAGO_STATE.score_block_brawl_reds {
            ARCHIPELAGO_STATE.score_block_brawl_reds = v;
        }
    }
    if key == f"RFBB_b_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}" {
        let v = value.parse_int().unwrap();
        if v > ARCHIPELAGO_STATE.score_block_brawl_blues {
            ARCHIPELAGO_STATE.score_block_brawl_blues = v;
        }
    }
    if key == f"RFBB_g_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}" {
        let v = value.parse_int().unwrap();
        if v > ARCHIPELAGO_STATE.score_block_brawl_greens {
            ARCHIPELAGO_STATE.score_block_brawl_greens = v;
        }
    }
    if key == f"RFBB_y_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}" {
        let v = value.parse_int().unwrap();
        if v > ARCHIPELAGO_STATE.score_block_brawl_yellows {
            ARCHIPELAGO_STATE.score_block_brawl_yellows = v;
        }
    }
    if key == f"RFBBL_r_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}" {
        let v = value.parse_int().unwrap();
        if v > ARCHIPELAGO_STATE.score_block_blub_reds {
            ARCHIPELAGO_STATE.score_block_blub_reds = v;
        }
    }
    if key == f"RFBBL_b_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}" {
        let v = value.parse_int().unwrap();
        if v > ARCHIPELAGO_STATE.score_block_blub_blues {
            ARCHIPELAGO_STATE.score_block_blub_blues = v;
        }
    }
    if key == f"RFBBL_g_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}" {
        let v = value.parse_int().unwrap();
        if v > ARCHIPELAGO_STATE.score_block_blub_greens {
            ARCHIPELAGO_STATE.score_block_blub_greens = v;
        }
    }
    if key == f"RFBBL_y_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}" {
        let v = value.parse_int().unwrap();
        if v > ARCHIPELAGO_STATE.score_block_blub_yellows {
            ARCHIPELAGO_STATE.score_block_blub_yellows = v;
        }
    }
}

fn archipelago_retrieved_list(key: string, value: List<int>){
    if key == f"RFObjRan_{ARCHIPELAGO_ROOM_INFO.this_player_team}_{ARCHIPELAGO_ROOM_INFO.this_player_slot}" {
        for id in value {
            if !ARCHIPELAGO_STATE.object_rando_triggered.contains(id) {
                ARCHIPELAGO_STATE.object_rando_triggered.push(id);
                if id < 11060000 {
                    ARCHIPELAGO_STATE.object_rando_score += 1;
                    archipelago_send_check_OR(10180000 + ARCHIPELAGO_STATE.object_rando_score);

                    let cluster = (id - 11010000) / 100;
                    let plat = (id - 11010000) % 100;
                    Tas::trigger_element_by_type(cluster-1, "Platform", plat-1);
                } else {
                    ARCHIPELAGO_STATE.object_rando_score += 1;
                    archipelago_send_check_OR(10180000 + ARCHIPELAGO_STATE.object_rando_score);
                    ARCHIPELAGO_STATE.object_rando_score += 1;
                    archipelago_send_check_OR(10180000 + ARCHIPELAGO_STATE.object_rando_score);
                    ARCHIPELAGO_STATE.object_rando_score += 1;
                    archipelago_send_check_OR(10180000 + ARCHIPELAGO_STATE.object_rando_score);
                    ARCHIPELAGO_STATE.object_rando_score += 1;
                    archipelago_send_check_OR(10180000 + ARCHIPELAGO_STATE.object_rando_score);
                    ARCHIPELAGO_STATE.object_rando_score += 1;
                    archipelago_send_check_OR(10180000 + ARCHIPELAGO_STATE.object_rando_score);

                    let cluster = (id - 11060000) / 100;
                    let plat = (id - 11060000) % 100;
                    match Tas::get_vanilla_cube(cluster-1, plat-1) {
                        Option::Some(cube) => { Tas::collect_cube(cube); },
                        Option::None => {}
                    }
                }
            }
        }
    }
}

fn archipelago_send_check(id: int){
    // CHANGE THIS BACK PLLLLLLLEEEEEEAAAAASE TO NOT DOUBLE DUPLICATE LOCATION CHECKS
    if ARCHIPELAGO_STATE.checked_locations.contains(id) {
        return;
    }
    Tas::archipelago_send_check(id);
    archipelago_checked_location(id);
}
fn archipelago_send_check_OR(id: int){
    if ARCHIPELAGO_STATE.gamemode == 22 && id == 10180340 {
        let loc = Location { x: 2625., y: -2250., z: 1357. };
        Tas::set_location(loc);
        ARCHIPELAGO_STATE.has_goaled = true;
        Tas::set_screen_percentage(SETTINGS.screen_percentage, SETTINGS.screen_percentage);
        Tas::set_camera(0,0);
        Tas::trigger_goal_animation();
    }
    if ARCHIPELAGO_STATE.object_rando_scores.contains(id - 10180000) {
        archipelago_send_check(id);
        ARCHIPELAGO_STATE.object_rando_scores.remove(id - 10180000);
    }
    if ARCHIPELAGO_STATE.object_rando_scores.len() > 0 {
        ARCHIPELAGO_STATE.object_rando_next_check = f"{ARCHIPELAGO_STATE.object_rando_scores.values().min().unwrap()}";
        ARCHIPELAGO_STATE.object_rando_done = false;
    }else{
        ARCHIPELAGO_STATE.object_rando_next_check = "-";
        ARCHIPELAGO_STATE.object_rando_done = true;
    }
}


fn archipelago_activate_stepped_on_one_button(id: int){
    if ARCHIPELAGO_STATE.gamemode != 0 {
        return;
    }
    let cluster = (id - 10000000) / 100;
    let plat = (id - 10000000) % 100;
    Tas::disable_button(cluster-1, plat-1);
}

fn archipelago_activate_stepped_on_buttons(num: int){
    for id in ARCHIPELAGO_STATE.stepped_on_buttons {
        let cluster = (id - 10000000) / 100;
        if cluster != num {
            continue;
        }
        let plat = (id - 10000000) % 100;
        // ap_log_1(f"Activating button at cluster {cluster} plat {plat}");
        Tas::disable_button(cluster-1, plat-1);
    }
}

fn archipelago_activate_stepped_on_platforms(list: List<int>){
    if ARCHIPELAGO_STATE.gamemode != 0 {
        return;
    }
    let mut list2 = list;
    if list2.len() == 0 {
        list2 = ARCHIPELAGO_STATE.stepped_on_platforms;
    }
    for id in list2 {
        let cluster = (id - 10010000) / 100;
        let plat = (id - 10010000) % 100;

        Tas::trigger_element_by_type(cluster-1, "Platform", plat-1);
        // ap_log_1(f"Activating platform at cluster {cluster} plat {plat} for MR");
    }
}

fn archipelago_object_rando_activate_stuff(list: List<int>){
    if ARCHIPELAGO_STATE.gamemode != 22 {
        return;
    }
    let mut list2 = list;
    if list2.len() == 0 {
        list2 = ARCHIPELAGO_STATE.object_rando_triggered;
    }
    for id in list2 {
        if id < 11060000 {
            let cluster = (id - 11010000) / 100;
            let plat = (id - 11010000) % 100;
            Tas::trigger_element_by_type(cluster-1, "Platform", plat-1);
        } else {
            let cluster = (id - 11060000) / 100;
            let plat = (id - 11060000) % 100;
            match Tas::get_vanilla_cube(cluster-1, plat-1) {
                Option::Some(cube) => { Tas::collect_cube(cube); },
                Option::None => {}
            }
        }
    }
}

fn collect_all_vanilla_cubes(){
    let all_cubes = Tas::get_vanilla_cubes();
    for cube in all_cubes {
        Tas::collect_cube(cube);
    }
}
fn disable_collision_vanilla_cubes(){
    let all_cubes = Tas::get_vanilla_cubes();
    for cube in all_cubes {
        Tas::set_cube_collision(cube, false);
    }
}
fn archipelago_collect_one_collected_cube(id: int){
    if ARCHIPELAGO_STATE.gamemode != 0 {
        return;
    }
    let cluster = (id - 10060000) / 100;
    let plat = (id - 10060000) % 100;

    match Tas::get_vanilla_cube(cluster-1, plat-1) {
        Option::Some(cube) => { Tas::collect_cube(cube); },
        Option::None => {}
    }
}
fn archipelago_collect_collected_cubes(){
    if ARCHIPELAGO_STATE.cubes_options == 9{
        collect_all_vanilla_cubes();
    }else{
        for id in ARCHIPELAGO_STATE.collected_cubes {
            let cluster = (id - 10060000) / 100;
            let plat = (id - 10060000) % 100;

            match Tas::get_vanilla_cube(cluster-1, plat-1) {
                Option::Some(cube) => { Tas::collect_cube(cube); },
                Option::None => {}
            }
        }

        let all_cubes = Tas::get_vanilla_cubes();
        for cube in all_cubes {
            Tas::set_cube_color(cube, Color { red: 1., green: 0., blue: 0., alpha: 1. });
            Tas::set_cube_scale(cube, 2.0);
        }

        if ARCHIPELAGO_STATE.cubes_options == 1 && !ARCHIPELAGO_STATE.red_cubes_bag {  // red
            for cube in all_cubes {
                Tas::set_cube_color(cube, Color { red: 0., green: 0., blue: 0., alpha: 1. });
                Tas::set_cube_collision(cube, false);
            }
        }
    }
}

fn archipelago_collect_one_collected_extra_cube(loc_collected: int){
    if ARCHIPELAGO_STATE.gamemode != 0 {
        return;
    }
    let mut i = 0;
    let mut found_index = Option::None;
    for loc in ARCHIPELAGO_STATE.extra_cubes_locs {
        if loc == loc_collected {
            found_index = Option::Some(i);
            break;
        }
        i += 1;
    }
    match found_index {
        Option::Some(pos) => {
            let intid = ARCHIPELAGO_STATE.extra_cubes_int_ids.get(pos).unwrap();
            Tas::collect_cube(intid);
        },
        Option::None => {}
    }
}
fn archipelago_received_slot_data(key: string, value: string){
    //ap_log_1(f"Received slot data: {key} = {value}");
    if key == "ap_world_version" {
        ARCHIPELAGO_STATE.apworld_version = value.slice(1, -1);

        if ARCHIPELAGO_STATE.apworld_version != ARCHIPELAGO_STATE.mod_version && 
            ARCHIPELAGO_STATE.apworld_version != ARCHIPELAGO_STATE.mod_version.slice(0,-1) &&
            ARCHIPELAGO_STATE.apworld_version.slice(0,-1) != ARCHIPELAGO_STATE.mod_version {
                
            ap_log_error("Incorrect version, please use the correct mod (all releases are on the same github page)\n");
            ap_log_error(f"You are looking for a version that starts with {ARCHIPELAGO_STATE.apworld_version} \n");
            archipelago_disconnected(f"YOU NEED VERSION {ARCHIPELAGO_STATE.apworld_version} TO LOG IN");
        }

        MAP_EDITOR_STATE.map = Tas::original_map();
        Tas::apply_map(MAP_EDITOR_STATE.map);
        ARCHIPELAGO_STATE.original_map = true;

    }
    
    if key == "required_grass" {
        ARCHIPELAGO_STATE.required_grass = value.parse_int().unwrap();
    }

    if key == "goal_t"{
        ARCHIPELAGO_STATE.goal_t = value.slice(1, -1);
    }

    if key == "goal_c" {
        ARCHIPELAGO_STATE.goal_c = value.parse_int().unwrap();
    }

    if key == "goal_p" {
        ARCHIPELAGO_STATE.goal_p = value.parse_int().unwrap();
    }

    if key == "goal_known" {
        let known = value == "true";
        if known {
            ARCHIPELAGO_STATE.goal_known_start = true;
            ARCHIPELAGO_STATE.goal_known = true;
        } else {
            ARCHIPELAGO_STATE.goal_known_start = false;
            ARCHIPELAGO_STATE.goal_known = false;
        }
    }

    if key == "death_link" && value == "1" {
        Tas::set_death_link(true);
    }

    if key == "cubes" {
        ARCHIPELAGO_STATE.cubes_options = value.parse_int().unwrap();
    }
    if key == "extra_cubes" {
        ARCHIPELAGO_STATE.extra_cubes_options = value.parse_int().unwrap();
    }
    if key == "has_clique" {
        if value == "true" {
            ARCHIPELAGO_STATE.has_clique = true;
        }
    }
    if key == "see_other_players" {
        if value.parse_int().unwrap() > 0 {
            Tas::set_bounce(value.parse_int().unwrap());
        }
    }
    if key == "relocate_minigame_seed" {
        ARCHIPELAGO_STATE.relocate_seed = value.parse_float().unwrap();
    }
    if key == "object_rando_max" {
        ARCHIPELAGO_STATE.object_rando_max = value.parse_int().unwrap();
    }
}

fn archipelago_received_slot_data_list_of_ints(key: string, value: List<int>){
    if key == "object_rando_thresholds" {
        ARCHIPELAGO_STATE.object_rando_thresholds = value;
    }
    if key == "object_rando_scores" {
        ARCHIPELAGO_STATE.object_rando_scores = Set::new();
        for score in value {
            ARCHIPELAGO_STATE.object_rando_scores.insert(score);
        }
    }
    if key.starts_with("object_rando_groups") {
        ARCHIPELAGO_STATE.object_rando_groups.push(value);
    }
    if key == "seeker_platforms" {
        ARCHIPELAGO_STATE.seeker_platforms = value;
    }
    if key == "og_randomizer_order" {
        ARCHIPELAGO_STATE.og_randomizer_order = value;
    }
    if key == "rando_mountain_order" {
        ARCHIPELAGO_STATE.rando_mountain_order = value;
    }
    if key == "trollfunct_platforms" {
        ARCHIPELAGO_STATE.trollfunct_platforms = value;
    }
    if key == "trollfunct_buttons" {
        ARCHIPELAGO_STATE.trollfunct_buttons = value;
    }
}

fn archipelago_received_slot_data_list_list(key: string, value: List<List<int>>){
    if key == "object_rando_groups" {
        ARCHIPELAGO_STATE.object_rando_groups = value;
    }
}
