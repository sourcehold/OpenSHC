#include "OpenSHC/Globals/DAT_MissionAestheticsDefinedData.hpp"

namespace OpenSHC {

// The original's initial values, taken from its .data.
__declspec(selectany)
__declspec(align(4)) OpenSHC::Game::MissionAestheticsDefinedData DAT_MissionAestheticsDefinedData = {
    "action_fair.bik", // RandomEvent1VideoName
    "action_plague.bik", // RandomEvent2VideoName
    "action_wheat_die.bik", // RandomEvent3VideoName
    "action_hops_die.bik", // RandomEvent4VideoName
    "action_apples_die.bik", // RandomEvent5VideoName
    "action_trees_die.bik", // RandomEvent6VideoName
    "action_rabbits.bik", // RandomEvent7VideoName
    "action_wolves.bik", // RandomEvent8VideoName
    "action_bandits.bik", // RandomEvent9VideoName
    "action_mad_cows.bik", // RandomEvent10VideoName
    "action_archers.bik", // RandomEvent11VideoName
    "action_marriage.bik", // RandomEvent12VideoName
    "action_jester.bik", // RandomEvent13VideoName
    "action_steal_bread.bik", // RandomEvent14VideoName
    "action_fire.bik", // RandomEvent15VideoName
    { { TEXT("crusaders_mission1a.map"), TEXT("crusaders_mission1b.map"), TEXT("crusaders_mission1c.map"),
          TEXT("crusaders_mission1d.map"), TEXT("crusaders_mission1e.map") },
        { TEXT("crusaders_mission2a.map"), TEXT("crusaders_mission2b.map"), TEXT("crusaders_mission2c.map"),
            TEXT("crusaders_mission2d.map"), TEXT("crusaders_mission2e.map") },
        { TEXT("crusaders_mission3a.map"), TEXT("crusaders_mission3b.map"), TEXT("crusaders_mission3c.map"),
            TEXT("crusaders_mission3d.map"), TEXT("crusaders_mission3e.map") },
        { TEXT("crusaders_mission4a.map"), TEXT("crusaders_mission4b.map"), TEXT("crusaders_mission4c.map"),
            TEXT("crusaders_mission4d.map"), TEXT("crusaders_mission4e.map") } }, // missionMapNames
    "", // field_0x8c
    "tutor", // field_0x90
    "titles", // field_0x94
    "briefing", // field_0x98
    "adviser", // field_0x9c
    "rt_taunt", // field_0xa0
    "rt_anger", // field_0xa4
    "rt_plead", // field_0xa8
    "rt_vict", // field_0xac
    "sn_taunt", // field_0xb0
    "sn_anger", // field_0xb4
    "sn_plead", // field_0xb8
    "sn_vict", // field_0xbc
    "pg_taunt", // field_0xc0
    "pg_anger", // field_0xc4
    "pg_plead", // field_0xc8
    "pg_vict", // field_0xcc
    "wf_taunt", // field_0xd0
    "wf_anger", // field_0xd4
    "wf_plead", // field_0xd8
    "wf_vict", // field_0xdc
    "ap_event", // field_0xe0
    "ap_civil", // field_0xe4
    "ap_milit", // field_0xe8
    "ap_narra", // field_0xec
    "enemy_attack17.wav", // field_0xf0
    "enemy_attack18.wav", // field_0xf4
    "enemy_attack19.wav", // field_0xf8
    "enemy_attack20.wav", // field_0xfc
    "enemy_attack21.wav", // field_0x100
    "enemy_attack22.wav", // field_0x104
    "enemy_attack_23.wav", // field_0x108
    "enemy_attack_24.wav", // field_0x10c
    "general_message4.wav", // field_0x110
    "general_message5.wav", // field_0x114
    "general_message6.wav", // field_0x118
    "general_message7.wav", // field_0x11c
    "general_message3.wav", // field_0x120
    "general_message8.wav", // field_0x124
    "general_message1.wav", // field_0x128
    { "null.wav", "general_message23.wav", "general_message24.wav", "general_message25.wav", "general_message26.wav",
        "general_message27.wav", "general_message28.wav", "general_message29.wav", "general_message30.wav",
        "general_message31.wav", "general_message32.wav", "general_message33.wav", "general_message34.wav",
        "general_message35.wav", "general_message36.wav", "general_message37.wav",
        "general_message38.wav" }, // field_0x12c
    { 156, 9, 10, 11, 12 }, // field_0x170
    { { "all_taunt_01.wav", "rt_taunt_01.wav", "sn_taunt_01.wav", "pg_taunt_03.wav", "wf_taunt_01.wav",
          "sa_taunt_01.wav", "ca_taunt_01.wav", "su_taunt_01.wav", "ri_taunt_01.wav", "fr_taunt_01.wav",
          "ph_taunt_01.wav", "wa_taunt_01.wav", "em_taunt_01.wav", "ni_taunt_01.wav", "sh_taunt_01.wav",
          "ma_taunt_01.wav", "ab_taunt_01.wav" },
        { "all_taunt_02.wav", "rt_taunt_02.wav", "sn_taunt_04.wav", "pg_taunt_04.wav", "wf_taunt_02.wav",
            "sa_taunt_02.wav", "ca_taunt_02.wav", "su_taunt_02.wav", "ri_taunt_02.wav", "fr_taunt_02.wav",
            "ph_taunt_02.wav", "wa_taunt_02.wav", "em_taunt_02.wav", "ni_taunt_02.wav", "sh_taunt_02.wav",
            "ma_taunt_02.wav", "ab_taunt_02.wav" },
        { "all_taunt_03.wav", "rt_taunt_05.wav", "sn_taunt_05.wav", "pg_taunt_06.wav", "wf_taunt_05.wav",
            "sa_taunt_03.wav", "ca_taunt_03.wav", "su_taunt_03.wav", "ri_taunt_03.wav", "fr_taunt_03.wav",
            "ph_taunt_03.wav", "wa_taunt_03.wav", "em_taunt_03.wav", "ni_taunt_03.wav", "sh_taunt_03.wav",
            "ma_taunt_03.wav", "ab_taunt_03.wav" },
        { "all_taunt_04.wav", "rt_taunt_08.wav", "sn_taunt_07.wav", "pg_taunt_07.wav", "wf_taunt_06.wav",
            "sa_taunt_04.wav", "ca_taunt_04.wav", "su_taunt_04.wav", "ri_taunt_04.wav", "fr_taunt_04.wav",
            "ph_taunt_04.wav", "wa_taunt_04.wav", "em_taunt_04.wav", "ni_taunt_04.wav", "sh_taunt_04.wav",
            "ma_taunt_04.wav", "ab_taunt_04.wav" },
        { "all_anger_01.wav", "rt_anger_04.wav", "sn_anger_03.wav", "pg_anger_04.wav", "wf_anger_04.wav",
            "sa_anger_01.wav", "ca_anger_01.wav", "su_anger_01.wav", "ri_anger_01.wav", "fr_anger_01.wav",
            "ph_anger_01.wav", "wa_anger_01.wav", "em_anger_01.wav", "ni_anger_01.wav", "sh_anger_01.wav",
            "ma_anger_01.wav", "ab_anger_01.wav" },
        { "all_anger_02.wav", "rt_anger_01.wav", "sn_anger_04.wav", "pg_anger_02.wav", "wf_anger_02.wav",
            "sa_anger_02.wav", "ca_anger_02.wav", "su_anger_02.wav", "ri_anger_02.wav", "fr_anger_02.wav",
            "ph_anger_02.wav", "wa_anger_02.wav", "em_anger_02.wav", "ni_anger_02.wav", "sh_anger_02.wav",
            "ma_anger_02.wav", "ab_anger_02.wav" },
        { "all_plead_01.wav", "rt_plead_01.wav", "sn_plead_01.wav", "pg_plead_01.wav", "wf_plead_01.wav",
            "sa_plead_01.wav", "ca_plead_01.wav", "su_plead_01.wav", "ri_plead_01.wav", "fr_plead_01.wav",
            "ph_plead_01.wav", "wa_plead_01.wav", "em_plead_01.wav", "ni_plead_01.wav", "sh_plead_01.wav",
            "ma_plead_01.wav", "ab_plead_01.wav" },
        { "all_plead_02.wav", "rt_plead_04.wav", "sn_plead_04.wav", "pg_plead_03.wav", "wf_plead_03.wav",
            "sa_nervous_01.wav", "ca_nervous_01.wav", "su_nervous_01.wav", "ri_nervous_01.wav", "fr_nervous_01.wav",
            "ph_nervous_01.wav", "wa_nervous_01.wav", "em_nervous_01.wav", "ni_nervous_01.wav", "sh_nervous_01.wav",
            "ma_nervous_01.wav", "ab_nervous_01.wav" },
        { "all_plead_03.wav", "rt_plead_03.wav", "sn_plead_03.wav", "pg_plead_04.wav", "wf_plead_04.wav",
            "sa_nervous_02.wav", "ca_nervous_02.wav", "su_nervous_02.wav", "ri_nervous_02.wav", "fr_nervous_02.wav",
            "ph_nervous_02.wav", "wa_nervous_02.wav", "em_nervous_02.wav", "ni_nervous_02.wav", "sh_nervous_02.wav",
            "ma_nervous_02.wav", "ab_nervous_02.wav" },
        { "all_vict_01.wav", "rt_vict_01.wav", "sn_vict_02.wav", "pg_vict_01.wav", "wf_vict_02.wav", "sa_vict_01.wav",
            "ca_vict_01.wav", "su_vict_01.wav", "ri_vict_01.wav", "fr_vict_01.wav", "ph_vict_01.wav", "wa_vict_01.wav",
            "em_vict_01.wav", "ni_vict_01.wav", "sh_vict_01.wav", "ma_vict_01.wav", "ab_vict_01.wav" },
        { "all_vict_02.wav", "rt_vict_02.wav", "sn_taunt_03.wav", "pg_vict_02.wav", "wf_taunt_04.wav", "sa_vict_02.wav",
            "ca_vict_02.wav", "su_vict_02.wav", "ri_vict_02.wav", "fr_vict_02.wav", "ph_vict_02.wav", "wa_vict_02.wav",
            "em_vict_02.wav", "ni_vict_02.wav", "sh_vict_02.wav", "ma_vict_02.wav", "ab_vict_02.wav" },
        { "all_vict_03.wav", "rt_vict_04.wav", "sn_vict_03.wav", "pg_vict_03.wav", "wf_vict_01.wav", "sa_vict_03.wav",
            "ca_vict_03.wav", "su_vict_03.wav", "ri_vict_03.wav", "fr_vict_03.wav", "ph_vict_03.wav", "wa_vict_03.wav",
            "em_vict_03.wav", "ni_vict_03.wav", "sh_vict_03.wav", "ma_vict_03.wav", "ab_vict_03.wav" },
        { "all_vict_04.wav", "rt_vict_03.wav", "sn_vict_04.wav", "pg_taunt_02.wav", "all_taunt_01.wav",
            "sa_vict_04.wav", "ca_vict_04.wav", "su_vict_04.wav", "ri_vict_04.wav", "fr_vict_04.wav", "ph_vict_04.wav",
            "wa_vict_04.wav", "em_vict_04.wav", "ni_vict_04.wav", "sh_vict_04.wav", "ma_vict_04.wav",
            "ab_vict_04.wav" },
        { "all_req_01.wav", "all_req_01.wav", "all_req_01.wav", "all_req_01.wav", "all_req_01.wav", "sa_req_01.wav",
            "ca_req_01.wav", "su_req_01.wav", "ri_req_01.wav", "fr_req_01.wav", "ph_req_01.wav", "wa_req_01.wav",
            "em_req_01.wav", "ni_req_01.wav", "sh_req_01.wav", "ma_req_01.wav", "ab_req_01.wav" },
        { "all_thanks_01.wav", "all_thanks_01.wav", "all_thanks_01.wav", "all_thanks_01.wav", "all_thanks_01.wav",
            "sa_thanks_01.wav", "ca_thanks_01.wav", "su_thanks_01.wav", "ri_thanks_01.wav", "fr_thanks_01.wav",
            "ph_thanks_01.wav", "wa_thanks_01.wav", "em_thanks_01.wav", "ni_thanks_01.wav", "sh_thanks_01.wav",
            "ma_thanks_01.wav", "ab_thanks_01.wav" },
        { "all_ally_death_01.wav", "rt_anger_02.wav", "all_ally_death_01.wav", "pg_plead_02.wav",
            "all_ally_death_01.wav", "sa_ally_death_01.wav", "ca_ally_death_01.wav", "su_ally_death_01.wav",
            "ri_ally_death_01.wav", "fr_ally_death_01.wav", "ph_ally_death_01.wav", "wa_ally_death_01.wav",
            "em_ally_death_01.wav", "ni_ally_death_01.wav", "sh_ally_death_01.wav", "ma_ally_death_01.wav",
            "ab_ally_death_01.wav" },
        { "all_congrats_01.wav", "all_congrats_01.wav", "all_congrats_01.wav", "all_congrats_01.wav",
            "all_congrats_01.wav", "sa_congrats_01.wav", "ca_congrats_01.wav", "su_congrats_01.wav",
            "ri_congrats_01.wav", "fr_congrats_01.wav", "ph_congrats_01.wav", "wa_congrats_01.wav",
            "em_congrats_01.wav", "ni_congrats_01.wav", "sh_congrats_01.wav", "ma_congrats_01.wav",
            "ab_congrats_01.wav" },
        { "all_boast_01.wav", "all_boast_01.wav", "all_boast_01.wav", "all_boast_01.wav", "all_boast_01.wav",
            "sa_boast_01.wav", "ca_boast_01.wav", "su_boast_01.wav", "ri_boast_01.wav", "fr_boast_01.wav",
            "ph_boast_01.wav", "wa_boast_01.wav", "em_boast_01.wav", "ni_boast_01.wav", "sh_boast_01.wav",
            "ma_boast_01.wav", "ab_boast_01.wav" },
        { "all_help_01.wav", "all_help_01.wav", "all_help_01.wav", "all_help_01.wav", "all_help_01.wav",
            "sa_help_01.wav", "ca_help_01.wav", "su_help_01.wav", "ri_help_01.wav", "fr_help_01.wav", "ph_help_01.wav",
            "wa_help_01.wav", "em_help_01.wav", "ni_help_01.wav", "sh_help_01.wav", "ma_help_01.wav",
            "ab_help_01.wav" },
        { "all_extra_01.wav", "all_extra_01.wav", "all_extra_01.wav", "all_extra_01.wav", "all_extra_01.wav",
            "sa_extra_01.wav", "ca_extra_01.wav", "su_extra_01.wav", "ri_extra_01.wav", "fr_extra_01.wav",
            "ph_extra_01.wav", "wa_extra_01.wav", "em_extra_01.wav", "ni_extra_01.wav", "sh_extra_01.wav",
            "ma_extra_01.wav", "ab_extra_01.wav" },
        { "all_kick_player_01.wav", "rt_kick_player.wav", "sn_kick_player.wav", "pg_kick_player.wav",
            "wf_kick_player.wav", "sa_kick_player_01.wav", "ca_kick_player_01.wav", "su_kick_player_01.wav",
            "ri_kick_player_01.wav", "fr_kick_player_01.wav", "ph_kick_player_01.wav", "wa_kick_player_01.wav",
            "em_kick_player_01.wav", "ni_kick_player_01.wav", "sh_kick_player_01.wav", "ma_kick_player_01.wav",
            "ab_kick_player_01.wav" },
        { "all_add_player_01.wav", "rt_add_player.wav", "sn_add_player.wav", "pg_add_player.wav", "wf_add_player.wav",
            "sa_add_player_01.wav", "ca_add_player_01.wav", "su_add_player_01.wav", "ri_add_player_01.wav",
            "fr_add_player_01.wav", "ph_add_player_01.wav", "wa_add_player_01.wav", "em_add_player_01.wav",
            "ni_add_player_01.wav", "sh_add_player_01.wav", "ma_add_player_01.wav", "ab_add_player_01.wav" },
        { "all_siege_01.wav", "all_siege_01.wav", "all_siege_01.wav", "all_siege_01.wav", "all_siege_01.wav",
            "sa_siege_01.wav", "ca_siege_01.wav", "su_siege_01.wav", "ri_siege_01.wav", "fr_siege_01.wav",
            "ph_siege_01.wav", "wa_siege_01.wav", "em_siege_01.wav", "ni_siege_01.wav", "sh_siege_01.wav",
            "ma_siege_01.wav", "ab_siege_01.wav" },
        { "all_noattack_01.wav", "all_noattack_01.wav", "all_noattack_01.wav", "all_noattack_01.wav",
            "all_noattack_01.wav", "sa_noattack_01.wav", "ca_noattack_01.wav", "su_noattack_01.wav",
            "ri_noattack_01.wav", "fr_noattack_01.wav", "ph_noattack_01.wav", "wa_noattack_01.wav",
            "em_noattack_01.wav", "ni_noattack_01.wav", "sh_noattack_01.wav", "ma_noattack_01.wav",
            "ab_noattack_01.wav" },
        { "all_noattack_02.wav", "all_noattack_02.wav", "all_noattack_02.wav", "all_noattack_02.wav",
            "all_noattack_02.wav", "sa_noattack_02.wav", "ca_noattack_02.wav", "su_noattack_02.wav",
            "ri_noattack_02.wav", "fr_noattack_02.wav", "ph_noattack_02.wav", "wa_noattack_02.wav",
            "em_noattack_02.wav", "ni_noattack_02.wav", "sh_noattack_02.wav", "ma_noattack_02.wav",
            "ab_noattack_02.wav" },
        { "all_nohelp_01.wav", "all_nohelp_01.wav", "all_nohelp_01.wav", "all_nohelp_01.wav", "all_nohelp_01.wav",
            "sa_nohelp_01.wav", "ca_nohelp_01.wav", "su_nohelp_01.wav", "ri_nohelp_01.wav", "fr_nohelp_01.wav",
            "ph_nohelp_01.wav", "wa_nohelp_01.wav", "em_nohelp_01.wav", "ni_nohelp_01.wav", "sh_nohelp_01.wav",
            "ma_nohelp_01.wav", "ab_nohelp_01.wav" },
        { "all_nohelp_02.wav", "all_nohelp_02.wav", "all_nohelp_02.wav", "all_nohelp_02.wav", "all_nohelp_02.wav",
            "sa_nohelp_02.wav", "ca_nohelp_02.wav", "su_nohelp_02.wav", "ri_nohelp_02.wav", "fr_nohelp_02.wav",
            "ph_nohelp_02.wav", "wa_nohelp_02.wav", "em_nohelp_02.wav", "ni_nohelp_02.wav", "sh_nohelp_02.wav",
            "ma_nohelp_02.wav", "ab_nohelp_02.wav" },
        { "all_notsent_01.wav", "all_notsent_01.wav", "all_notsent_01.wav", "all_notsent_01.wav", "all_notsent_01.wav",
            "sa_notsent_01.wav", "ca_notsent_01.wav", "su_notsent_01.wav", "ri_notsent_01.wav", "fr_notsent_01.wav",
            "ph_notsent_01.wav", "wa_notsent_01.wav", "em_notsent_01.wav", "ni_notsent_01.wav", "sh_notsent_01.wav",
            "ma_notsent_01.wav", "ab_notsent_01.wav" },
        { "all_sent_01.wav", "all_sent_01.wav", "all_sent_01.wav", "all_sent_01.wav", "all_sent_01.wav",
            "sa_sent_01.wav", "ca_sent_01.wav", "su_sent_01.wav", "ri_sent_01.wav", "fr_sent_01.wav", "ph_sent_01.wav",
            "wa_sent_01.wav", "em_sent_01.wav", "ni_sent_01.wav", "sh_sent_01.wav", "ma_sent_01.wav",
            "ab_sent_01.wav" },
        { "all_team_winning_01.wav", "all_team_winning_01.wav", "all_team_winning_01.wav", "all_team_winning_01.wav",
            "all_team_winning_01.wav", "sa_team_winning_01.wav", "ca_team_winning_01.wav", "su_team_winning_01.wav",
            "ri_team_winning_01.wav", "fr_team_winning_01.wav", "ph_team_winning_01.wav", "wa_team_winning_01.wav",
            "em_team_winning_01.wav", "ni_team_winning_01.wav", "sh_team_winning_01.wav", "ma_team_winning_01.wav",
            "ab_team_winning_01.wav" },
        { "all_team_losing_01.wav", "all_team_losing_01.wav", "all_team_losing_01.wav", "all_team_losing_01.wav",
            "all_team_losing_01.wav", "sa_team_losing_01.wav", "ca_team_losing_01.wav", "su_team_losing_01.wav",
            "ri_team_losing_01.wav", "fr_team_losing_01.wav", "ph_team_losing_01.wav", "wa_team_losing_01.wav",
            "em_team_losing_01.wav", "ni_team_losing_01.wav", "sh_team_losing_01.wav", "ma_team_losing_01.wav",
            "ab_team_losing_01.wav" },
        { "all_helpsent_01.wav", "all_helpsent_01.wav", "all_helpsent_01.wav", "all_helpsent_01.wav",
            "all_helpsent_01.wav", "sa_helpsent_01.wav", "ca_helpsent_01.wav", "su_helpsent_01.wav",
            "ri_helpsent_01.wav", "fr_helpsent_01.wav", "ph_helpsent_01.wav", "wa_helpsent_01.wav",
            "em_helpsent_01.wav", "ni_helpsent_01.wav", "sh_helpsent_01.wav", "ma_helpsent_01.wav",
            "ab_helpsent_01.wav" },
        { "all_willattack_01.wav", "all_willattack_01.wav", "all_willattack_01.wav", "all_willattack_01.wav",
            "all_willattack_01.wav", "sa_willattack_01.wav", "ca_willattack_01.wav", "su_willattack_01.wav",
            "ri_willattack_01.wav", "fr_willattack_01.wav", "ph_willattack_01.wav", "wa_willattack_01.wav",
            "em_willattack_01.wav", "ni_willattack_01.wav", "sh_willattack_01.wav", "ma_willattack_01.wav",
            "ab_willattack_01.wav" } }, // field_0x184
    10, // field_0xa48
    10, // field_0xa4c
    5, // field_0xa50
    5, // field_0xa54
    20, // field_0xa58
    20, // field_0xa5c
    5, // field_0xa60
    { { "null.bik", "rt_taunt2.bik", "sn_taunt1.bik", "pg_taunt1.bik", "wf_taunt1.bik", "saladin_taunting.bik",
          "bad_arab_taunt.bik", "sultan_taunt.bik", "richard_taunting.bik", "fred_taunt.bik", "philip_natural.bik",
          "vizir_taunt.bik", "emir_taunt.bik", "nazir_angry.bik", "sheriff_taunt.bik", "ma_taunt.bik",
          "abbot_confident.bik" },
        { "null.bik", "rt_taunt1.bik", "sn_taunt2.bik", "pg_taunt2.bik", "wf_taunt2.bik", "saladin_taunting.bik",
            "bad_arab_anger.bik", "sultan_taunt.bik", "richard_taunting.bik", "fred_taunt.bik", "philip_taunt.bik",
            "vizir_angry.bik", "emir_natural.bik", "nazir_taunt.bik", "sheriff_natural.bik", "ma_taunt.bik",
            "abbot_confident.bik" },
        { "null.bik", "rt_taunt2.bik", "sn_taunt1.bik", "pg_taunt1.bik", "wf_taunt1.bik", "saladin_taunting.bik",
            "bad_arab_natural.bik", "sultan_taunt.bik", "richard_taunting.bik", "fred_natural.bik", "philip_taunt.bik",
            "vizir_taunt.bik", "emir_taunt.bik", "nazir_taunt.bik", "sheriff_anger.bik", "ma_angry.bik",
            "abbot_natural.bik" },
        { "null.bik", "rt_taunt1.bik", "sn_taunt2.bik", "pg_taunt2.bik", "wf_taunt2.bik", "saladin_taunting.bik",
            "bad_arab_taunt.bik", "sultan_taunt.bik", "richard_taunting.bik", "fred_taunt.bik", "philip_natural.bik",
            "vizir_angry.bik", "emir_taunt.bik", "nazir_taunt.bik", "sheriff_taunt.bik", "ma_taunt.bik",
            "abbot_confident.bik" },
        { "null.bik", "rt_anger1.bik", "sn_anger1.bik", "pg_anger1.bik", "wf_anger1.bik", "saladin_angry.bik",
            "bad_arab_anger.bik", "sultan_anger.bik", "richard_nervous.bik", "fred_anger.bik", "philip_nervous.bik",
            "vizir_angry.bik", "emir_angry.bik", "nazir_angry.bik", "sheriff_anger.bik", "ma_nervous.bik",
            "abbot_angry.bik" },
        { "null.bik", "rt_anger1.bik", "sn_anger1.bik", "pg_anger1.bik", "wf_anger1.bik", "saladin_angry.bik",
            "bad_arab_anger.bik", "sultan_anger.bik", "richard_nervous.bik", "fred_natural.bik", "philip_anger.bik",
            "vizir_angry.bik", "emir_nervous.bik", "nazir_angry.bik", "sheriff_anger.bik", "ma_nervous.bik",
            "abbot_nervous.bik" },
        { "null.bik", "rt_plead1.bik", "sn_plead2.bik", "pg_plead1.bik", "wf_plead1.bik", "saladin_nervous.bik",
            "bad_arab_nervous.bik", "sultan_nervous.bik", "richard_nervous.bik", "fred_anger.bik", "philip_nervous.bik",
            "vizir_nervous.bik", "emir_nervous.bik", "nazir_nervous.bik", "sheriff_nervous.bik", "ma_nervous.bik",
            "abbot_natural.bik" },
        { "null.bik", "rt_plead2.bik", "sn_plead2.bik", "pg_plead2.bik", "wf_plead2.bik", "saladin_nervous.bik",
            "bad_arab_nervous.bik", "sultan_nervous.bik", "richard_nervous.bik", "fred_nervous.bik",
            "philip_nervous.bik", "vizir_nervous.bik", "emir_nervous.bik", "nazir_nervous.bik", "sheriff_nervous.bik",
            "ma_nervous.bik", "abbot_nervous.bik" },
        { "null.bik", "rt_plead3.bik", "sn_plead2.bik", "pg_plead1.bik", "wf_plead1.bik", "saladin_nervous.bik",
            "bad_arab_nervous.bik", "sultan_nervous.bik", "richard_anger.bik", "fred_nervous.bik", "philip_anger.bik",
            "vizir_natural.bik", "emir_nervous.bik", "nazir_nervous.bik", "sheriff_nervous.bik", "ma_natural.bik",
            "abbot_nervous.bik" },
        { "null.bik", "rt_vict1.bik", "sn_vict2.bik", "pg_vict1.bik", "wf_vict1.bik", "saladin_natural.bik",
            "bad_arab_natural.bik", "sultan_natural.bik", "richard_natural.bik", "fred_taunt.bik", "philip_natural.bik",
            "vizir_taunt.bik", "emir_taunt.bik", "nazir_natural.bik", "sheriff_natural.bik", "ma_taunt.bik",
            "abbot_confident.bik" },
        { "null.bik", "rt_vict1.bik", "sn_vict1.bik", "pg_vict2.bik", "wf_vict2.bik", "saladin_natural.bik",
            "bad_arab_taunt.bik", "sultan_natural.bik", "richard_taunting.bik", "fred_natural.bik",
            "philip_natural.bik", "vizir_natural.bik", "emir_natural.bik", "nazir_taunt.bik", "sheriff_taunt.bik",
            "ma_taunt.bik", "abbot_confident.bik" },
        { "null.bik", "rt_vict1.bik", "sn_vict1.bik", "pg_vict3.bik", "wf_vict1.bik", "saladin_taunting.bik",
            "bad_arab_natural.bik", "sultan_taunt.bik", "richard_natural.bik", "fred_anger.bik", "philip_taunt.bik",
            "vizir_angry.bik", "emir_taunt.bik", "nazir_taunt.bik", "sheriff_natural.bik", "ma_angry.bik",
            "abbot_angry.bik" },
        { "null.bik", "rt_vict1.bik", "sn_taunt1.bik", "pg_vict1.bik", "bad_soldier_taunt.bik", "saladin_natural.bik",
            "bad_arab_natural.bik", "sultan_taunt.bik", "richard_natural.bik", "fred_taunt.bik", "philip_natural.bik",
            "vizir_taunt.bik", "emir_taunt.bik", "nazir_natural.bik", "sheriff_natural.bik", "ma_taunt.bik",
            "abbot_confident.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_natural.bik", "bad_arab_natural.bik", "sultan_natural.bik",
            "richard_natural.bik", "fred_nervous.bik", "philip_taunt.bik", "vizir_nervous.bik", "emir_nervous.bik",
            "nazir_angry.bik", "sheriff_nervous.bik", "ma_nervous.bik", "abbot_nervous.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_natural.bik", "bad_arab_natural.bik", "sultan_natural.bik",
            "richard_natural.bik", "fred_taunt.bik", "philip_taunt.bik", "vizir_nervous.bik", "emir_natural.bik",
            "nazir_natural.bik", "sheriff_natural.bik", "ma_taunt.bik", "abbot_natural.bik" },
        { "null.bik", "rt_anger1.bik", "bad_soldier_nevous.bik", "pg_plead1.bik", "bad_soldier_nevous.bik",
            "saladin_nervous.bik", "bad_arab_nervous.bik", "sultan_nervous.bik", "richard_nervous.bik",
            "fred_anger.bik", "philip_anger.bik", "vizir_taunt.bik", "emir_nervous.bik", "nazir_nervous.bik",
            "sheriff_nervous.bik", "ma_nervous.bik", "abbot_nervous.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_natural.bik", "bad_arab_taunt.bik", "sultan_natural.bik",
            "richard_natural.bik", "fred_natural.bik", "philip_natural.bik", "vizir_angry.bik", "emir_taunt.bik",
            "nazir_natural.bik", "sheriff_natural.bik", "ma_taunt.bik", "abbot_natural.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_natural.bik", "bad_arab_anger.bik", "sultan_taunt.bik",
            "richard_taunting.bik", "fred_natural.bik", "philip_natural.bik", "vizir_taunt.bik", "emir_natural.bik",
            "nazir_taunt.bik", "sheriff_taunt.bik", "ma_taunt.bik", "abbot_confident.bik" },
        { "null.bik", "bad_soldier_nevous.bik", "bad_soldier_nevous.bik", "bad_soldier_nevous.bik",
            "bad_soldier_nevous.bik", "saladin_nervous.bik", "bad_arab_anger.bik", "sultan_anger.bik",
            "richard_nervous.bik", "fred_anger.bik", "philip_nervous.bik", "vizir_natural.bik", "emir_nervous.bik",
            "nazir_nervous.bik", "sheriff_nervous.bik", "ma_nervous.bik", "abbot_nervous.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_natural.bik", "bad_arab_taunt.bik", "sultan_natural.bik",
            "richard_natural.bik", "fred_taunt.bik", "philip_natural.bik", "vizir_angry.bik", "emir_natural.bik",
            "nazir_natural.bik", "sheriff_taunt.bik", "ma_natural.bik", "abbot_natural.bik" },
        { "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik",
            "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik" },
        { "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik",
            "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik", "null.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_natural.bik", "bad_arab_natural.bik", "sultan_taunt.bik",
            "richard_natural.bik", "fred_taunt.bik", "philip_natural.bik", "vizir_natural.bik", "emir_natural.bik",
            "nazir_angry.bik", "sheriff_taunt.bik", "ma_natural.bik", "abbot_natural.bik" },
        { "null.bik", "bad_soldier_nevous.bik", "bad_soldier_nevous.bik", "bad_soldier_nevous.bik",
            "bad_soldier_nevous.bik", "saladin_nervous.bik", "bad_arab_taunt.bik", "sultan_nervous.bik",
            "richard_nervous.bik", "fred_anger.bik", "philip_nervous.bik", "vizir_natural.bik", "emir_angry.bik",
            "nazir_angry.bik", "sheriff_anger.bik", "ma_nervous.bik", "abbot_confident.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_angry.bik", "bad_arab_anger.bik", "sultan_nervous.bik",
            "richard_nervous.bik", "fred_anger.bik", "philip_anger.bik", "vizir_taunt.bik", "emir_angry.bik",
            "nazir_taunt.bik", "sheriff_nervous.bik", "ma_nervous.bik", "abbot_natural.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_angry.bik", "bad_arab_natural.bik", "sultan_nervous.bik",
            "richard_nervous.bik", "fred_anger.bik", "philip_anger.bik", "vizir_natural.bik", "emir_angry.bik",
            "nazir_taunt.bik", "sheriff_nervous.bik", "ma_nervous.bik", "abbot_nervous.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_nervous.bik", "bad_arab_natural.bik", "sultan_nervous.bik",
            "richard_nervous.bik", "fred_natural.bik", "philip_nervous.bik", "vizir_taunt.bik", "emir_angry.bik",
            "nazir_angry.bik", "sheriff_natural.bik", "ma_nervous.bik", "abbot_angry.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_nervous.bik", "bad_arab_natural.bik", "sultan_taunt.bik",
            "richard_nervous.bik", "fred_anger.bik", "philip_natural.bik", "vizir_nervous.bik", "emir_angry.bik",
            "nazir_angry.bik", "sheriff_anger.bik", "ma_angry.bik", "abbot_angry.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_natural.bik", "bad_arab_natural.bik", "sultan_anger.bik",
            "richard_natural.bik", "fred_natural.bik", "philip_taunt.bik", "vizir_nervous.bik", "emir_natural.bik",
            "nazir_taunt.bik", "sheriff_natural.bik", "ma_natural.bik", "abbot_natural.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_taunting.bik", "bad_arab_taunt.bik", "sultan_natural.bik",
            "richard_taunting.bik", "fred_natural.bik", "philip_anger.bik", "vizir_taunt.bik", "emir_taunt.bik",
            "nazir_natural.bik", "sheriff_natural.bik", "ma_natural.bik", "abbot_confident.bik" },
        { "null.bik", "bad_soldier_nevous.bik", "bad_soldier_nevous.bik", "bad_soldier_nevous.bik",
            "bad_soldier_nevous.bik", "saladin_nervous.bik", "bad_arab_nervous.bik", "sultan_nervous.bik",
            "richard_nervous.bik", "fred_nervous.bik", "philip_natural.bik", "vizir_angry.bik", "emir_angry.bik",
            "nazir_nervous.bik", "sheriff_nervous.bik", "ma_nervous.bik", "abbot_nervous.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_natural.bik", "bad_arab_natural.bik", "sultan_taunt.bik",
            "richard_natural.bik", "fred_natural.bik", "philip_natural.bik", "vizir_taunt.bik", "emir_natural.bik",
            "nazir_natural.bik", "sheriff_natural.bik", "ma_taunt.bik", "abbot_confident.bik" },
        { "null.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik", "bad_soldier_taunt.bik",
            "bad_soldier_taunt.bik", "saladin_taunting.bik", "bad_arab_natural.bik", "sultan_natural.bik",
            "richard_natural.bik", "fred_natural.bik", "philip_natural.bik", "vizir_taunt.bik", "emir_natural.bik",
            "nazir_natural.bik", "sheriff_taunt.bik", "ma_natural.bik", "abbot_natural.bik" } }, // field_0xa64
    { 157, 158, 160, 159, 161, 220, 170 }, // field_0x1328
    { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0,
        0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0,
        0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 0,
        1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0,
        0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 0,
        1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 1, 1, 1, 1, 0, 0, 1, 1,
        1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 1,
        0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0,
        0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0,
        0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1, 0, 1, 0,
        0, 1, 1, 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 0, 1, 0, 1, 0, 0,
        1, 1, 1, 0, 1, 0, 1, 0, 0, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1, 1, 1, 1, 1, 1, 0, 1, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 1,
        0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1 }, // unknown3
    { 0 }, // field_0x218c
    { 0, 5000, 10000, 15000 }, // MissionScoreByDifficulty
    { 50, 100, 150, 200 }, // DifficultyEventMultipliers
    { 0, 10, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 1, 1, 0, 1, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 0, 0, 0, 1,
        1 }, // EventConditionMinValue
    { 0, 500, 0, 0, 25000, 10000, 10000, 10000, 0, 0, 0, 0, 0, 1000, 1000, 0, 100, 10000, 0, 0, 100, 100, 5, 5, 0, 0, 0,
        0, 0, 0, 100, 10, 0, 0, 0, 0, 0, 0, 0, 60 }, // EventConditionMaxValue
    { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
        1, 1 }, // EventConditionValueScale
    { 0, 0, 2, 0, 0, 1, 1, 1, 0, 0, 0, 0, 0, 2, 2, 0, 0, 1 }, // EventConditionParamKind
    { { 0 }, { 0 }, { 0 }, { 0 }, { 0 }, { 10, 11, 12, 13, 14, 2, 3, 4, 6, 8, 9, 17, 18, 19, 20, 21, 22, 23, 24, -1 },
        { 10, 11, 12, 13, 14, 2, 3, 4, 6, 8, 9, 17, 18, 19, 20, 21, 22, 23, 24, -1 },
        { 10, 11, 12, 13, 14, 2, 3, 4, 6, 8, 9, 17, 18, 19, 20, 21, 22, 23, 24, -1 }, { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
        { 0 }, { 0 }, { 0 }, { 0 },
        { 10, 11, 12, 13, 14, 2, 3, 4, 6, 8, 9, 17, 18, 19, 20, 21, 22, 23, 24, -1 } }, // EventConditionOptionValues
    { 0 }, // field_0x30c4
    0, // field_0x3128
    { 0 }, // BuildingAvailabilityRowOrder
    { 156, 0, 50, 51, 52, 0, 53, 0, 54, 55, 56, 57, 58, 59, 60, 61, 0, 62, 63, 64, 65, 66, 67, 68,
        69 }, // EventConditionOptionTextOffsets
    { 3, 4, 5, 6, 12 }, // field_0x3448
    { 2, 3, 4, 6, 8, 9, 10, 11, 12, 13, 14, 15, 17, 18, 19, 20, 21, 22, 23, 24, 16 }, // field_0x345c
    { 5000, 200, 1000, 200, 200, 200, 1000, 1000, 1000, 1000, 200, 50000, 200, 200, 200, 200, 200, 200, 200, 200, 100,
        100, 100, 100, 100, 100, 100, 100, 100, 100, 100, 0, 200, 200, 200, 200, 200, 200, 200, 200 }, // field_0x34b4
    { 50, 51, 52, 53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 200, 100, 400, 100, 200, 100, 100,
        100, 100, 100 }, // field_0x3554
    { 200, 100, 200, 100, 100, 100, 50, 100, 50, 10, 10, 10, 10, 10, 50, 10, 200, 200, 200, 50, 100, 100, 50,
        10 }, // InvasionUnitLimits
    { 70, 71, 72, 73, 74, 75, 76, 98, 99, 162 }, // field_0x362c
    { { 32, { { 60, -49 } } }, { 33, { { 61, -49 } } }, { 34, { { 62, -49 } } }, { 35, { { 63, -49 } } },
        { 36, { { 64, -49 } } }, { 21, { { 110, -11 } } }, { 22, { { 111, -11 } } }, { 23, { { 112, -11 } } },
        { 24, { { 113, -11 } } }, { 25, { { 114, -11 } } }, { 12, { { 25, 26, 27 } } }, { 15, { { 46 } } },
        { 10, { { 86 } } }, { 9, { { 87 } } }, { 8, { { 81 } } }, { 27, { { 140, 141, 142 }, { 143, -17, -12 } } },
        { 29, { { 102, -12, -18 }, { 144, 145 } } }, { 91, { { 101, -12, -19 }, { 146, 147 } } },
        { 31, { { 106, 107, -12 } } }, { 30, { { 105, -12 } } }, { 16, { { 148, -12 } } }, { 17, { { 98, -12 } } },
        { 204, { { 99, -12 } } }, { 279, { { 312, -12 } } }, { 11, { { 65, -14 } } }, { 66, { { 88, -14 } } },
        { 67, { { 89, -14 } } }, { 139, { { 180, -14 } } }, { 47, { { 330 } } }, { 332, { { 342 } } },
        { 134, { { 190 } } }, { 135, { { 191 } } }, { 136, { { 192 } } }, { 137, { { 193 } } }, { 138, { { 194 } } },
        { 133, { { 210, -14 } } }, { 197, { { 211, -14 } } }, { 45, { { 52 } } }, { 41, { { 56, 55 } } },
        { 43, { { 90 } } }, { 44, { { 91 } } }, { 49, { { 77 } } }, { 51, { { 83 } } }, { 52, { { 84 } } },
        { 53, { { 85 } } }, { 54, { { 50 } } }, { 55, { { 82 } } }, { 62, { { 78 } } }, { 58, { { 70 } } },
        { 59, { { 72 } } }, { 60, { { 71 } } }, { 61, { { 73 } } }, { 46, { { 80 } } }, { 48, { { 74 } } },
        { 56, { { 75 } } }, { 57, { { 76 } } }, { 64, { { 92 } } }, { 42, { { 51 } } }, { 39, { { 54 } } },
        { 65, { { 93 } } }, { 101, { { 95 } } }, { 102, { { 96 } } }, { 103, { { 97 } } },
        { 93, { { 120, 122, 123 }, { 121, 160, 166 }, { 169, 175, -15 } } }, { 125, { { 177, 176, -33 } } },
        { 322, { { 358 } } }, { -1 } }, // BuildingNameRelatedStructArray
    { 0, 2, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
        32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 56, 57, 58, 59,
        60, 61, 62, 63, 64, 65, 66, 67, 68, 69, 70 }, // BuildingAvailabilityStructIndexForNameArray
    { 0 }, // padding_0x41e0
    { { "Tutorial_1.wav", "Null.wav", "Null.wav" }, { "Tutorial_2.wav", "Null.wav", "Null.wav" },
        { "Tutorial_3a.wav", "Tutorial_3b.wav", "Tutorial_3c.wav" },
        { "Tutorial_4a.wav", "Tutorial_4b.wav", "Tutorial_4c.wav" }, { "Tutorial_5.wav", "Null.wav", "Null.wav" },
        { "Tutorial_6a.wav", "Tutorial_6b.wav", "Null.wav" }, { "Tutorial_7.wav", "Null.wav", "Null.wav" },
        { "Tutorial_8a.wav", "Tutorial_8b.wav", "Null.wav" },
        { "Tutorial_9a.wav", "Tutorial_9b.wav", "Tutorial_9c.wav" },
        { "Tutorial_10a.wav", "Tutorial_10b.wav", "Null.wav" }, { "Tutorial_11.wav", "Null.wav", "Null.wav" },
        { "Tutorial_12a.wav", "Tutorial_12b.wav", "Null.wav" }, { "Tutorial_13.wav", "Null.wav", "Null.wav" },
        { "Tutorial_14a.wav", "Tutorial_14b.wav", "Null.wav" }, { "Tutorial_15.wav", "Null.wav", "Null.wav" },
        { "Tutorial_16.wav", "Null.wav", "Null.wav" }, { "Tutorial_17a.wav", "Tutorial_17b.wav", "Null.wav" },
        { "Tutorial_18.wav", "Null.wav", "Null.wav" }, { "Tutorial_19.wav", "Null.wav", "Null.wav" },
        { "Tutorial_20.wav", "Null.wav", "Null.wav" }, { "Tutorial_21.wav", "Null.wav", "Null.wav" },
        { "Tutorial_22.wav", "Null.wav", "Null.wav" }, { "Tutorial_23.wav", "Null.wav", "Null.wav" },
        { "Tutorial_24.wav", "Null.wav", "Null.wav" }, { "Tutorial_25.wav", "Null.wav", "Null.wav" },
        { "Tutorial_26.wav", "Null.wav", "Null.wav" }, { "Tutorial_27.wav", "Null.wav", "Null.wav" },
        { "Tutorial_28.wav", "Null.wav", "Null.wav" }, { "Tutorial_29.wav", "Null.wav", "Null.wav" },
        { "Tutorial_30.wav", "Null.wav", "Null.wav" }, { "Tutorial_31a.wav", "Tutorial_31b.wav", "Null.wav" },
        { "Tutorial_32.wav", "Null.wav", "Null.wav" }, { "Tutorial_33.wav", "Null.wav", "Null.wav" },
        { "Tutorial_34.wav", "Null.wav", "Null.wav" }, { "Tutorial_35.wav", "Null.wav", "Null.wav" },
        { "Tutorial_36.wav", "Null.wav", "Null.wav" }, { "Tutorial_37.wav", "Null.wav", "Null.wav" },
        { "Tutorial_38.wav", "Null.wav", "Null.wav" }, { "Tutorial_39.wav", "Null.wav", "Null.wav" },
        { "Tutorial_40.wav", "Null.wav", "Null.wav" }, { "Tutorial_41.wav", "Null.wav", "Null.wav" },
        { "Tutorial_42.wav", "Null.wav", "Null.wav" }, { "Tutorial_43.wav", "Null.wav", "Null.wav" },
        { "Tutorial_44.wav", "Null.wav", "Null.wav" }, { "Tutorial_45.wav", "Null.wav", "Null.wav" },
        { "Tutorial_46.wav", "Null.wav", "Null.wav" } }, // field_0x41e4
    { 1, 1, 3, 3, 1, 2, 1, 2, 3, 2, 1, 2, 1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 1,
        1 }, // TutorialStepActionCount
    { 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0, 1 }, // TutorialStepShowsContinueButton
    { 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 2, 0, 0, 2 }, // TutorialStepSpeechTrigger
};

} // namespace OpenSHC
