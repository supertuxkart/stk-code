//
//  SuperTuxKart - a fun racing game with go-kart
//  Copyright (C) 2010-2015 Joerg Henrichs
//
//  This program is free software; you can redistribute it and/or
//  modify it under the terms of the GNU General Public License
//  as published by the Free Software Foundation; either version 3
//  of the License, or (at your option) any later version.
//
//  This program is distributed in the hope that it will be useful,
//  but WITHOUT ANY WARRANTY; without even the implied warranty of
//  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
//  GNU General Public License for more details.
//
//  You should have received a copy of the GNU General Public License
//  along with this program; if not, write to the Free Software
//  Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.

#ifndef SERVER_ONLY // No GUI files in server builds

#include "states_screens/race_result_gui.hpp"

#include "audio/music_manager.hpp"
#include "audio/sfx_manager.hpp"
#include "audio/sfx_base.hpp"
#include "challenges/challenge_status.hpp"
#include "challenges/story_mode_timer.hpp"
#include "challenges/unlock_manager.hpp"
#include "config/player_manager.hpp"
#include "config/stk_config.hpp"
#include "config/user_config.hpp"
#include "graphics/2dutils.hpp"
#include "graphics/material.hpp"
#include "guiengine/CGUISpriteBank.hpp"
#include "guiengine/engine.hpp"
#include "guiengine/message_queue.hpp"
#include "guiengine/modaldialog.hpp"
#include "guiengine/scalable_font.hpp"
#include "guiengine/screen_keyboard.hpp"
#include "guiengine/widget.hpp"
#include "guiengine/widgets/icon_button_widget.hpp"
#include "guiengine/widgets/label_widget.hpp"
#include "guiengine/widgets/list_widget.hpp"
#include "guiengine/widgets/ribbon_widget.hpp"
#include "io/file_manager.hpp"
#include "karts/controller/controller.hpp"
#include "karts/controller/end_controller.hpp"
#include "karts/controller/local_player_controller.hpp"
#include "karts/ghost_kart.hpp"
#include "karts/kart_properties.hpp"
#include "karts/kart_properties_manager.hpp"
#include "modes/cutscene_world.hpp"
#include "modes/demo_world.hpp"
#include "modes/capture_the_flag.hpp"
#include "modes/overworld.hpp"
#include "modes/soccer_world.hpp"
#include "network/network_config.hpp"
#include "network/stk_host.hpp"
#include "network/protocols/client_lobby.hpp"
#include "race/highscores.hpp"
#include "race/highscore_manager.hpp"
#include "replay/replay_play.hpp"
#include "replay/replay_recorder.hpp"
#include "scriptengine/property_animator.hpp"
#include "states_screens/cutscene_general.hpp"
#include "states_screens/feature_unlocked.hpp"
#include "states_screens/main_menu_screen.hpp"
#include "states_screens/online/networking_lobby.hpp"
#include "states_screens/options/options_screen_video.hpp"
#include "states_screens/race_setup_screen.hpp"
#include "tips/tips_manager.hpp"
#include "tracks/track.hpp"
#include "tracks/track_manager.hpp"
#include "utils/profiler.hpp"
#include "utils/random_generator.hpp"
#include "utils/string_utils.hpp"
#include "utils/translation.hpp"
#include "main_loop.hpp"

#include <algorithm>

/** Constructor, initialises internal data structures.
 */
RaceResultGUI::RaceResultGUI() : Screen("race_result.stkgui",
    /*pause race*/ false)
{
}   // RaceResultGUI

//-----------------------------------------------------------------------------
/** Besides calling init in the base class this makes all buttons of this
 *  screen invisible. The buttons will be displayed only once the animation is
 *  over.
 */
void RaceResultGUI::init()
{
    Screen::init();
    determineTableLayout();
    m_animation_state = RR_INIT;

    m_timer = 0;

    getWidget("operations")->setActive(false);
    getWidget("left")->setVisible(false);
    getWidget("middle")->setVisible(false);
    getWidget("right")->setVisible(false);

    m_started_race_over_music = false;
    music_manager->stopMusic();

    m_has_set_goal_lists = false;
    bool human_win = true;
    bool has_human_players = false;
    bool in_first_place = false;
    unsigned int num_karts = RaceManager::get()->getNumberOfKarts();
    for (unsigned int kart_id = 0; kart_id < num_karts; kart_id++)
    {
        const AbstractKart *kart = World::getWorld()->getKart(kart_id);
        if (kart->getController()->isLocalPlayerController())
        {
            has_human_players = true;
            human_win = human_win && kart->getRaceResult();

            if (RaceManager::get()->getMinorMode() == RaceManager::MINOR_MODE_FOLLOW_LEADER)
            {
                // It's possible the winning kart can get ahead of the leader.
                in_first_place = kart->getPosition() <= 2;
            }
            else
            {
                in_first_place = kart->getPosition() == 1;
            }
        }
    }

    m_finish_sound = SFXManager::get()->quickSound(
        human_win ? "race_finish_victory" : "race_finish");

    // Play different result music based on player kart positions.
    if (has_human_players)
    {
        if (human_win)
        {
            if (in_first_place)
            {
                // At least one player kart is in 1st place.
                m_race_over_music = stk_config->m_race_win_music;
            }
            else
            {
                // All player karts finished in winning positions, but none in 1st place.
                m_race_over_music = stk_config->m_race_neutral_music;
            }
        }
        else
        {
            // No player karts finished in winning positions.
            m_race_over_music = stk_config->m_race_lose_music;
        }
    }
    else
    {
        // For races with only AI karts and no human players.
        m_race_over_music = stk_config->m_race_neutral_music;
    }

    if (!m_finish_sound)
    {
        // If there is no finish sound (because sfx are disabled), start
        // the race over music here (since the race over music is only started
        // when the finish sound has been played).
        try
        {music_manager->startMusic(m_race_over_music);}
        catch (std::exception& e)
        {
            Log::error("RaceResultGUI", "Exception caught when "
                "trying to load music: %s", e.what());
        }
    }

    // Calculate how many track screenshots can fit into the "result-table" widget
    GUIEngine::Widget* result_table = getWidget("result-table");
    assert(result_table != NULL);
    m_sshot_height = (int)(UserConfigParams::m_height*0.1275);
    m_max_tracks = std::max(1, ((result_table->m_h - getFontHeight() * 5) /
        (m_sshot_height + SSHOT_SEPARATION))); //Show at least one

    // Calculate screenshot scrolling parameters
    const std::vector<std::string> tracks =
        RaceManager::get()->getGrandPrix().getTrackNames();
    int n_tracks = (int)tracks.size();
    int currentTrack = RaceManager::get()->getTrackNumber();
    m_start_track = currentTrack;
    if (n_tracks > m_max_tracks)
    {
        m_start_track = std::min(currentTrack, n_tracks - m_max_tracks);
        m_end_track = std::min(currentTrack + m_max_tracks, n_tracks);
    }
    else
    {
        m_start_track = 0;
        m_end_track = (int)tracks.size();
    }

    if (!human_win)
        scheduleTip();

    // Load the kart icons
    m_icon_bank = new irr::gui::STKModifiedSpriteBank( GUIEngine::getGUIEnv());

    for(unsigned int i=0; i<kart_properties_manager->getNumberOfKarts(); i++)
    {
        const KartProperties* prop = kart_properties_manager->getKartById(i);
        m_icon_bank->addTextureAsSprite(prop->getIconMaterial()->getTexture());
    }

    const KartProperties* prop = kart_properties_manager->getKart("tux");
    m_icon_default_kart = m_icon_bank->addTextureAsSprite(prop->getIconMaterial()->getTexture());

    // 128 is the height of the image file
    m_icon_bank->setScale(1.0f / 128.0f);
    m_icon_bank->setTargetIconSize(128, 128);

    m_red_goal_list = nullptr;
    m_blue_goal_list = nullptr;
}   // init

//-----------------------------------------------------------------------------
void RaceResultGUI::tearDown()
{
    Screen::tearDown();
    //m_font->setMonospaceDigits(m_was_monospace);

    if (m_finish_sound != NULL &&
        m_finish_sound->getStatus() == SFXBase::SFX_PLAYING)
    {
        m_finish_sound->stop();
    }

    if (m_has_set_goal_lists)
    {
        manualRemoveWidget(m_blue_goal_list);
        m_blue_goal_list->setIcons(NULL);
        delete m_blue_goal_list;
        manualRemoveWidget(m_red_goal_list);
        m_red_goal_list->setIcons(NULL);
        delete m_red_goal_list;
        m_has_set_goal_lists = false;
    }

    delete m_icon_bank;
    m_icon_bank = NULL;
}   // tearDown

//-----------------------------------------------------------------------------
/** Request the display of a tip relevant to the current game mode
 */
void RaceResultGUI::scheduleTip()
{
    // Only display a tip in local play and if there are tips
    if (NetworkConfig::get()->isNetworking() || TipsManager::get()->isEmpty())
        return;

    std::string tipset;
    // For races with powerups, pick at random
    // between the race-powerup and time-trial tipsets.
    if (RaceManager::get()->isLinearRaceMode() &&
        !RaceManager::get()->isTimeTrialMode())
    {
        RandomGenerator randgen;
        randgen.seed((int)StkTime::getTimeSinceEpoch());
        unsigned int racePowerupTipCount = TipsManager::get()->getTipCount("race-powerup");
        unsigned int raceTipCount = racePowerupTipCount + TipsManager::get()->getTipCount("time-trial");
        unsigned int randvalue = randgen.get(raceTipCount);
        tipset = (randvalue < racePowerupTipCount) ? "race-powerup" : "time-trial";
    }
    else if (RaceManager::get()->isSoccerMode())
    {
        tipset = "soccer";
    }
    else if (RaceManager::get()->isTimeTrialMode())
    {
        tipset = "time-trial";
    }
    else
    {
        return; // Don't show irrelevant tips
    }

    core::stringw tip = TipsManager::get()->getTip(tipset);
    core::stringw tips_string = _("Tip: %s", tip);
    MessageQueue::add(MessageQueue::MT_GENERIC, tips_string);
}   // scheduleTip

//-----------------------------------------------------------------------------
/** Makes the correct buttons visible again, and gives them the right label.
 *  1) If something was unlocked, only a 'next' button is displayed.
 */
void RaceResultGUI::enableAllButtons()
{
    GUIEngine::IconButtonWidget *left = getWidget<GUIEngine::IconButtonWidget>("left");
    GUIEngine::IconButtonWidget *middle = getWidget<GUIEngine::IconButtonWidget>("middle");
    GUIEngine::IconButtonWidget *right = getWidget<GUIEngine::IconButtonWidget>("right");
    GUIEngine::RibbonWidget *operations = getWidget<GUIEngine::RibbonWidget>("operations");
    operations->setActive(true);
    operations->setFocusForPlayer(PLAYER_ID_GAME_MASTER);

    auto makeContinueButton
    {
        [](GUIEngine::IconButtonWidget *button)
        {
            button->setLabel(_("Continue"));
            button->setImage("gui/icons/green_check.png");
        }
    };

    if (RaceManager::get()->getMajorMode() == RaceManager::MAJOR_MODE_GRAND_PRIX)
    {
        enableGPProgress();
    }

    // In benchmark mode, offer three options : saving the results to a file,
    // going back to the main menu, and going back to the video options
    if (RaceManager::get()->isBenchmarking())
    {
        right->setLabel(_("Back to video settings"));
        right->setImage("gui/icons/main_options.png");
        right->setVisible(true);
        operations->select("right", PLAYER_ID_GAME_MASTER);
        middle->setLabel(_("Save the test results"));
        middle->setImage("gui/icons/save.png");
        middle->setVisible(true);
        left->setLabel(_("Back to main menu"));
        left->setImage("gui/icons/back.png");
        left->setVisible(true);
        return;
    }

    // If we're in a network world, change the buttons text
    if (World::getWorld()->isNetworkWorld())
    {
        makeContinueButton(right);
        right->setVisible(true);
        operations->select("right", PLAYER_ID_GAME_MASTER);
        middle->setVisible(false);
        left->setLabel(_("Quit the server"));
        left->setImage("gui/icons/main_quit.png");
        left->setVisible(true);
        return;
    }

    // If something was unlocked
    // -------------------------

    // Note: Only returns greater than 0 for regular races, despite GPs
    // showing feature unlocked cutscene.  GPs have their own logic.
    int n = (int)PlayerManager::getCurrentPlayer()
        ->getRecentlyCompletedChallenges().size();

    if (n > 0 &&
         (RaceManager::get()->getMajorMode() != RaceManager::MAJOR_MODE_GRAND_PRIX ||
          RaceManager::get()->getTrackNumber() + 1 == RaceManager::get()->getNumOfTracks() ) )
    {
        makeContinueButton(middle);
        middle->setVisible(true);
        operations->select("middle", PLAYER_ID_GAME_MASTER);
    }
    else if (RaceManager::get()->getMajorMode() == RaceManager::MAJOR_MODE_GRAND_PRIX)
    {
        // In case of a GP:
        // ----------------
        makeContinueButton(middle);
        middle->setVisible(false);
        middle->setFocusable(false);
        left->setVisible(false);
        left->setFocusable(false);

        // Two continue buttons to make sure the buttons in the bar is balanced
        makeContinueButton(right);
        right->setVisible(true);

        if (RaceManager::get()->getTrackNumber() + 1 < RaceManager::get()->getNumOfTracks())
        {
            left->setLabel(_("Abort Grand Prix"));
            left->setImage("gui/icons/race_giveup.png");
            left->setVisible(true);
            left->setFocusable(true);
            operations->select("right", PLAYER_ID_GAME_MASTER);
        }
        else
        {
            right->setVisible(false);
            right->setFocusable(false);
            middle->setVisible(true);
            operations->select("middle", PLAYER_ID_GAME_MASTER);
        }

    }
    else
    {
        // Normal race
        // -----------

        right->setLabel(_("Restart"));
        right->setImage("gui/icons/restart.png");
        right->setVisible(true);
        operations->select("right", PLAYER_ID_GAME_MASTER);
        if (RaceManager::get()->raceWasStartedFromOverworld())
        {
            middle->setVisible(false);
            left->setLabel(_("Back to challenge selection"));
            left->setImage("gui/icons/back.png");
        }
        else
        {
            middle->setImage("gui/icons/main_race.png");
            if (RaceManager::get()->isRecordingRace())
            {
                middle->setLabel(_("Race against the new ghost replay"));
                middle->setVisible(!World::getWorld()->hasRaceEndedEarly());
            }
            else
            {
                middle->setLabel(_("Setup New Race"));
                middle->setVisible(true);
            }
            left->setLabel(_("Back to the menu"));
            left->setImage("gui/icons/back.png");
        }
        left->setVisible(true);
    }
}   // enableAllButtons

//-----------------------------------------------------------------------------
void RaceResultGUI::eventCallback(GUIEngine::Widget* widget,
    const std::string& name, const int playerID)
{
    int n_tracks = RaceManager::get()->getGrandPrix().getNumberOfTracks();
    if (name == "up_button")
    {
        if (n_tracks > m_max_tracks && m_start_track > 0)
        {
            m_start_track--;
            m_end_track--;
            displayScreenShots();
        }
    }
    else if (name == "down_button")
    {
        if (n_tracks > m_max_tracks && m_start_track < (n_tracks - m_max_tracks))
        {
            m_start_track++;
            m_end_track++;
            displayScreenShots();
        }
    }
    else if (name == "operations")
    {
        const std::string& action =
            getWidget<GUIEngine::RibbonWidget>("operations")->getSelectionIDString(PLAYER_ID_GAME_MASTER);

        // User pressed "Continue" button, go from race results to overall GP results
        if (m_animation_state == RR_WAITING_GP_RESULT && action == "middle")
        {
            GUIEngine::IconButtonWidget *middle = getWidget<GUIEngine::IconButtonWidget>("middle");
            middle->setVisible(false);
            getWidget("operations")->setActive(false);
            m_all_row_infos = m_all_row_info_waiting;
            m_animation_state = RR_OLD_GP_RESULTS;
            m_timer = 0;
            return;
        }

        // If we're playing online :
        if (World::getWorld()->isNetworkWorld())
        {
            if (action == "right") // Continue button (return to server lobby)
            {
                // Signal to the server that this client is back in the lobby now.
                auto cl = LobbyProtocol::get<ClientLobby>();
                if (cl)
                    cl->doneWithResults();
                getWidget<GUIEngine::IconButtonWidget>("right")->setLabel(_("Waiting for others"));
            }
            if (action == "left") // Quit server (return to online lan / wan menu)
            {
                RaceManager::get()->clearNetworkGrandPrixResult();
                if (STKHost::existHost())
                {
                    STKHost::get()->shutdown();
                }
                RaceManager::get()->exitRace();
                RaceManager::get()->setAIKartOverride("");
                StateManager::get()->resetAndSetStack(
                    NetworkConfig::get()->getResetScreens().data());
                NetworkConfig::get()->unsetNetworking();
            }
            return;
        }

        // If something was unlocked, the 'continue' button is
        // used to trigger the unlocked feature(s) cutscene.
        // ---------------------------------------------------------
        PlayerProfile *player = PlayerManager::getCurrentPlayer();

        // Note: Only returns greater than 0 for regular races, despite GPs
        // showing feature unlocked cutscene.  GPs have their own logic.
        int n = (int)player->getRecentlyCompletedChallenges().size();

        if (n > 0 &&
             (RaceManager::get()->getMajorMode() != RaceManager::MAJOR_MODE_GRAND_PRIX ||
              RaceManager::get()->getTrackNumber() + 1 == RaceManager::get()->getNumOfTracks() ) )
        {
            if (action == "middle")
            {
                if (RaceManager::get()->getMajorMode() == RaceManager::MAJOR_MODE_GRAND_PRIX)
                {
                    cleanupGPProgress();
                }

                std::vector<const ChallengeData*> unlocked = player->getRecentlyCompletedChallenges();

                bool gameCompleted = false;
                for (unsigned int n = 0; n < unlocked.size(); n++)
                {
                    if (unlocked[n]->getChallengeId() == "fortmagma")
                    {
                        gameCompleted = true;
                        story_mode_timer->stopTimer();
                        player->setFinished();
                        player->setStoryModeTimer(story_mode_timer->getStoryModeTime());
                        if (story_mode_timer->speedrunIsFinished())
                        {
                            player->setSpeedrunTimer(story_mode_timer->getSpeedrunTime());
                            player->setSpeedrunFinished();
                        }
                        break;
                    }
                }

                if (gameCompleted)
                {
                    // clear the race

                    // kart will no longer be available during cutscene, drop reference
                    StateManager::get()->getActivePlayer(playerID)->setKart(NULL);
                    PropertyAnimator::get()->clear();
                    World::deleteWorld();

                    CutsceneWorld::setUseDuration(true);
                    StateManager::get()->enterGameState();
                    RaceManager::get()->setMinorMode(RaceManager::MINOR_MODE_CUTSCENE);
                    RaceManager::get()->setNumKarts(0);
                    RaceManager::get()->setNumPlayers(0);
                    RaceManager::get()->startSingleRace("endcutscene", 999, false);

                    std::vector<std::string> parts;
                    parts.push_back("endcutscene");
                    ((CutsceneWorld*)World::getWorld())->setParts(parts);

                    CutSceneGeneral* scene = CutSceneGeneral::getInstance();
                    scene->push();
                }
                else
                {
                    StateManager::get()->popMenu();
                    PropertyAnimator::get()->clear();
                    World::deleteWorld();

                    CutsceneWorld::setUseDuration(false);
                    StateManager::get()->enterGameState();
                    RaceManager::get()->setMinorMode(RaceManager::MINOR_MODE_CUTSCENE);
                    RaceManager::get()->setNumKarts(0);
                    RaceManager::get()->setNumPlayers(0);
                    RaceManager::get()->startSingleRace("featunlocked", 999, RaceManager::get()->raceWasStartedFromOverworld());

                    FeatureUnlockedCutScene* scene =
                        FeatureUnlockedCutScene::getInstance();

                    scene->addTrophy(RaceManager::get()->getDifficulty(),false);
                    scene->findWhatWasUnlocked(RaceManager::get()->getDifficulty(),unlocked);
                    scene->push();
                    RaceManager::get()->setAIKartOverride("");

                    std::vector<std::string> parts;
                    parts.push_back("featunlocked");
                    ((CutsceneWorld*)World::getWorld())->setParts(parts);
                }

                PlayerManager::getCurrentPlayer()->clearUnlocked();

                return;
            }
            Log::warn("RaceResultGUI", "Incorrect event '%s' when things are unlocked.",
                action.c_str());
        }

        // Next check for GP
        // -----------------
        if (RaceManager::get()->getMajorMode() == RaceManager::MAJOR_MODE_GRAND_PRIX)
        {
            if (action == "right" || action == "middle")        // Next GP
            {
                cleanupGPProgress();
                StateManager::get()->popMenu();
                RaceManager::get()->next();
            }
            else if (action == "left")        // Abort
            {
                new MessageDialog(_("Do you really want to abort the Grand Prix?"),
                    MessageDialog::MESSAGE_DIALOG_CONFIRM, this,
                    /*delete_listener*/false, /*from_queue*/false,
                    /*width*/0.6f, /*height*/0.6f, /*focus_on_cancel*/true);
            }
            else if (!getWidget(action.c_str())->isVisible())
            {
                Log::warn("RaceResultGUI", "Incorrect event '%s' when things are unlocked.",
                    action.c_str());
            }
            return;
        }

        if (RaceManager::get()->isBenchmarking())
        {
            if (action == "middle") // Save benchmark results
            {
                profiler.writeToFile();

                // Disable the saving button to make it clearer that it has been done
                getWidget<GUIEngine::IconButtonWidget>("middle")->setActive(false);
                // Also push a confirmation to the message queue
                core::stringw msg = _("Performance report saved in \"%s\".",
                    StringUtils::utf8ToWide(file_manager->getStdoutDir()));
                MessageQueue::add(MessageQueue::MT_GENERIC, msg);
            }
            else                    // Leave to menu or video settings
            {
                // Turn off benchmark mode and leave
                RaceManager::get()->setBenchmarking(false);
                RaceManager::get()->exitRace();
                RaceManager::get()->setAIKartOverride("");

                // We first go the main menu in both situations, because the back button
                // in the settings will not work as expected otherwise.
                StateManager::get()->resetAndGoToScreen(MainMenuScreen::getInstance());
                // If the video settings is requested, we then immediately go there
                if (action == "right")
                    OptionsScreenVideo::getInstance()->push();
            }
            return;
        }

        StateManager::get()->popMenu();
        if (action == "right")        // Restart
        {
            RaceManager::get()->rerunRace();
        }
        else if (action == "middle")                 // Setup new race
        {
            // Save current race data for race against new ghost
            std::string track_name = RaceManager::get()->getTrackName();
            int laps = RaceManager::get()->getNumLaps();
            bool reverse = RaceManager::get()->getReverseTrack();
            bool new_ghost_race = RaceManager::get()->isRecordingRace();

            RaceManager::get()->exitRace();
            RaceManager::get()->setAIKartOverride("");

            //If pressing continue quickly in a losing challenge
            if (RaceManager::get()->raceWasStartedFromOverworld())
            {
                StateManager::get()->resetAndGoToScreen(MainMenuScreen::getInstance());
                OverWorld::enterOverWorld();
            }
            // Special case : race against a newly saved ghost
            else if (new_ghost_race)
            {
                ReplayPlay::get()->loadAllReplayFile();
                unsigned long long int last_uid = ReplayRecorder::get()->getLastUID();
                ReplayPlay::get()->setReplayFileByUID(last_uid);

                RaceManager::get()->setRecordRace(true);
                RaceManager::get()->setRaceGhostKarts(true);

                RaceManager::get()->setNumKarts(RaceManager::get()->getNumLocalPlayers());

                // Disable accidentally unlocking of a challenge
                PlayerManager::getCurrentPlayer()->setCurrentChallenge("");

                RaceManager::get()->setReverseTrack(reverse);
                RaceManager::get()->startSingleRace(track_name, laps, false);
            }
            else
            {
                Screen* newStack[] = { MainMenuScreen::getInstance(),
                                      RaceSetupScreen::getInstance(),
                                      NULL };
                StateManager::get()->resetAndSetStack(newStack);
            }
        }
        else if (action == "left")        // Back to main
        {
            // If benchmarking, turn off benchmark mode
            if (RaceManager::get()->isBenchmarking())
                RaceManager::get()->setBenchmarking(false);

            RaceManager::get()->exitRace();
            RaceManager::get()->setAIKartOverride("");
            StateManager::get()->resetAndGoToScreen(MainMenuScreen::getInstance());

            if (RaceManager::get()->raceWasStartedFromOverworld())
            {
                OverWorld::enterOverWorld();
            }
        }
    }
    else
        Log::warn("RaceResultGUI", "Incorrect event '%s' for normal race.",
            name.c_str());
    return;
}   // eventCallback

//-----------------------------------------------------------------------------
void RaceResultGUI::displayCTFResults()
{
    //Draw win text
    core::stringw result_text;
    video::SColor color = video::SColor(255, 255, 255, 255);
    gui::IGUIFont* font = GUIEngine::getTitleFont();
    int team_icon_height = font->getDimension(L"A").Height;
    int current_x = UserConfigParams::m_width / 2;
    RowInfo *ri = &(m_all_row_infos[0]);
    int current_y = (int)ri->m_y_pos;
    CaptureTheFlag* ctf = dynamic_cast<CaptureTheFlag*>(World::getWorld());
    const int red_score = ctf->getRedScore();
    const int blue_score = ctf->getBlueScore();

    GUIEngine::Widget *table_area = getWidget("result-table");
    int height = table_area->m_h + table_area->m_y;

    if (red_score > blue_score)
        result_text = _("Red Team Wins");
    else if (blue_score > red_score)
        result_text = _("Blue Team Wins");
    else
        result_text = _("It's a draw");

    core::rect<s32> pos(current_x, current_y, current_x, current_y);
    font->draw(result_text.c_str(), pos, color, true, true);

    core::dimension2du rect = font->getDimension(result_text.c_str());

    //Draw team scores:
    current_y += rect.Height;
    current_x /= 2;
    irr::video::ITexture* red_icon = irr_driver->getTexture(FileManager::GUI_ICON,
        "red_flag.png");
    irr::video::ITexture* blue_icon = irr_driver->getTexture(FileManager::GUI_ICON,
        "blue_flag.png");

    int team_icon_width = team_icon_height * (red_icon->getSize().Width / red_icon->getSize().Height);
    core::recti source_rect(core::vector2di(0, 0), red_icon->getSize());
    current_x -= team_icon_width/2;
    core::recti dest_rect(current_x, current_y,
        current_x + team_icon_width,
        current_y + team_icon_height);
    draw2DImage(red_icon, dest_rect, source_rect,
        NULL, NULL, true);
    current_x += UserConfigParams::m_width / 2;
    dest_rect = core::recti(current_x, current_y,
        current_x + team_icon_width,
        current_y + team_icon_height);
    draw2DImage(blue_icon, dest_rect, source_rect,
        NULL, NULL, true);

    result_text = StringUtils::toWString(blue_score);
    rect = font->getDimension(result_text.c_str());
    current_x += team_icon_width / 2;
    current_y += team_icon_height + rect.Height / 4;
    pos = core::rect<s32>(current_x, current_y, current_x, current_y);
    font->draw(result_text.c_str(), pos, color, true, false);

    current_x -= UserConfigParams::m_width / 2;
    result_text = StringUtils::toWString(red_score);
    pos = core::rect<s32>(current_x, current_y, current_x, current_y);
    font->draw(result_text.c_str(), pos, color, true, false);

    int center_x = UserConfigParams::m_width / 2;
    pos = core::rect<s32>(center_x, current_y, center_x, current_y);
    font->draw("-", pos, color, true, false);

    // The red team player scores:
    current_y += rect.Height / 2 + rect.Height / 4;
    drawCTFScorers(KART_TEAM_RED, current_x, current_y, height);
    current_x += UserConfigParams::m_width / 2;
    drawCTFScorers(KART_TEAM_BLUE, current_x, current_y, height);
} // displayCTFResults

//-----------------------------------------------------------------------------
/** Displays the CTF scorers for a team
 *  \param team The team for which to draw the scorers
 *  \param x Left limit of the scorers lists (both blue and red)
 *  \param y Top limit of the scorers lists
 *  \param height Maximum y of the table area (??) */
void RaceResultGUI::drawCTFScorers(KartTeam team, int x, int y, int height)
{
    CaptureTheFlag* ctf = dynamic_cast<CaptureTheFlag*>(World::getWorld());
    gui::IGUIFont* font = GUIEngine::getSmallFont();
    irr::video::ITexture* kart_icon;

    core::stringw result_text;
    video::SColor color = video::SColor(255, 255, 255, 255);
    video::SColor red_color = video::SColor(255, 255, 0, 0);

    int current_x = x;
    int current_y = y;
    core::dimension2du rect;
    core::rect<s32> pos(current_x, current_y, current_x, current_y);

    const unsigned num_karts = ctf->getNumKarts();
    for (unsigned int i = 0; i < num_karts; i++)
    {
        AbstractKart* kart = ctf->getKartAtPosition(i + 1);
        unsigned kart_id = kart->getWorldKartId();
        if (ctf->getKartTeam(kart_id) != team)
            continue;
        result_text = kart->getController()->getName();

        // add the country flag if available
        if (RaceManager::get()->getKartGlobalPlayerId(kart_id) > -1)
        {
            const core::stringw& flag = StringUtils::getCountryFlag(
                RaceManager::get()->getKartInfo(kart_id).getCountryCode());
            if (!flag.empty())
            {
                result_text += L" ";
                result_text += flag;
            }
        }
        result_text.append("  ");
        if (kart->isEliminated())
        {
            continue;
        }
        else
        {
            result_text.append(StringUtils::toWString(ctf->getKartScore(kart_id)));
        }

        rect = font->getDimension(result_text.c_str());
        current_y += rect.Height;

        if (current_y > height) break;

        pos = core::rect<s32>(current_x, current_y, current_x, current_y);
        font->draw(result_text, pos,
            kart->getController()->isLocalPlayerController() ?
            red_color : color, true, false);
        kart_icon = kart->getKartProperties()->getIconMaterial()->getTexture();
        core::recti source_rect = core::recti(core::vector2di(0, 0), kart_icon->getSize());
        irr::u32 offset_x =
            (irr::u32)(font->getDimension(result_text.c_str()).Width / 1.5f);
        core::recti dest_rect = core::recti(current_x - offset_x - m_width_icon, current_y,
            current_x - offset_x, current_y + m_width_icon);
        draw2DImage(kart_icon, dest_rect, source_rect, NULL, NULL, true);
    }
} // drawCTFScorers

//-----------------------------------------------------------------------------
void RaceResultGUI::unload()
{
    cleanupGPProgress();
    Screen::unload();
} // unload

//-----------------------------------------------------------------------------
void RaceResultGUI::onConfirm()
{
    //RaceManager::get()->saveGP(); // Save the aborted GP
    GUIEngine::ModalDialog::dismiss();
    cleanupGPProgress();
    StateManager::get()->popMenu();
    RaceManager::get()->exitRace();
    RaceManager::get()->setAIKartOverride("");
    StateManager::get()->resetAndGoToScreen(MainMenuScreen::getInstance());

    if (RaceManager::get()->raceWasStartedFromOverworld())
    {
        OverWorld::enterOverWorld();
    }
} // onConfirm

//-----------------------------------------------------------------------------
/** This determines the layout, i.e. the size of all columns, font size etc.
 */
void RaceResultGUI::determineTableLayout()
{
    GUIEngine::Widget *table_area = getWidget("result-table");

    m_font = GUIEngine::getFont();
    assert(m_font);
    //m_was_monospace = m_font->getMonospaceDigits();
    //m_font->setMonospaceDigits(true);
    WorldWithRank *rank_world = (WorldWithRank*)World::getWorld();

    unsigned int first_position = 1;
    unsigned int sta = RaceManager::get()->getNumSpareTireKarts();
    if (RaceManager::get()->isFollowMode())
        first_position = 2;

    // Use only the karts that are supposed to be displayed (and
    // ignore e.g. the leader in a FTL race).
    unsigned int num_karts = RaceManager::get()->getNumberOfKarts() - first_position + 1 - sta;

    // Remove previous entries to avoid reserved kart in network being displayed
    m_all_row_infos.clear();
    // In FTL races the leader kart is not displayed
    m_all_row_infos.resize(num_karts);

    // Determine the kart to display in the right order,
    // and the maximum width for the kart name column
    // -------------------------------------------------
    m_width_kart_name = 0;
    float max_finish_time = 0;

    FreeForAll* ffa = dynamic_cast<FreeForAll*>(World::getWorld());

    int time_precision = RaceManager::get()->currentModeTimePrecision();
    bool active_gp = (RaceManager::get()->getMajorMode() == RaceManager::MAJOR_MODE_GRAND_PRIX);

    auto cl = LobbyProtocol::get<ClientLobby>();
    for (unsigned int position = first_position;
        position <= RaceManager::get()->getNumberOfKarts() - sta; position++)
    {
        const AbstractKart *kart = rank_world->getKartAtPosition(position);

        if (ffa && kart->isEliminated())
            continue;
        // Save a pointer to the current row_info entry
        RowInfo *ri = &(m_all_row_infos[position - first_position]);
        ri->m_kart_id = kart->getWorldKartId();
        ri->m_is_player_kart = kart->getController()->isLocalPlayerController();
        ri->m_kart_name = kart->getController()->getName();
        if (RaceManager::get()->getKartGlobalPlayerId(kart->getWorldKartId()) > -1)
        {
            const core::stringw& flag = StringUtils::getCountryFlag(
                RaceManager::get()->getKartInfo(kart->getWorldKartId()).getCountryCode());
            if (!flag.empty())
            {
                ri->m_kart_name += L" ";
                ri->m_kart_name += flag;
            }
        }
        video::ITexture *icon =
            kart->getKartProperties()->getIconMaterial()->getTexture();
        ri->m_kart_icon = icon;
        ri->m_kart_color = RaceManager::get()->getKartColor(kart->getWorldKartId());

        // FTL karts will get a time assigned, they are not shown as eliminated
        if (kart->isEliminated() && RaceManager::get()->getMinorMode() == RaceManager::MINOR_MODE_3_STRIKES)
        {
            ri->m_finish_time_string = core::stringw(_("Eliminated after %s",
                StringUtils::toWString(StringUtils::timeToString(kart->getFinishTime(), time_precision))));
        }
        else if (kart->isEliminated() && !(RaceManager::get()->isFollowMode()))
        {
            ri->m_finish_time_string = core::stringw(_("Eliminated"));
        }
        else if (   RaceManager::get()->getMinorMode() == RaceManager::MINOR_MODE_FREE_FOR_ALL
                 || RaceManager::get()->isCTFMode())
        {
            assert(ffa);
            ri->m_finish_time_string =
                StringUtils::toWString(ffa->getKartScore(kart->getWorldKartId()));
        }
        else
        {
            const float time = kart->getFinishTime();
            if (time > max_finish_time) max_finish_time = time;
            std::string time_string = StringUtils::timeToString(time, time_precision);
            ri->m_finish_time_string = time_string.c_str();
        }
        if (cl && !cl->getRankingChanges().empty())
        {
            unsigned kart_id = kart->getWorldKartId();
            if (kart_id < cl->getRankingChanges().size())
            {
                ri->m_finish_time_string += L" ";
                float ranking_change = cl->getRankingChanges()[kart_id];
                if (ranking_change > 0)
                {
                    ri->m_finish_time_string += L"+";
                    ri->m_finish_time_string += StringUtils::toWString(ranking_change);
                }
                else
                    ri->m_finish_time_string += StringUtils::toWString(ranking_change);
            }
        }
        ri->m_laps = World::getWorld()->raceHasLaps() ?
            World::getWorld()->getFinishedLapsOfKart(ri->m_kart_id) : 0;

        core::dimension2du rect =
            m_font->getDimension(ri->m_kart_name.c_str());
        if (rect.Width > m_width_kart_name)
            m_width_kart_name = rect.Width;
    }   // for position

    std::string max_time = StringUtils::timeToString(max_finish_time, time_precision, true, /*display hours*/ active_gp);
    core::stringw string_max_time(max_time.c_str());
    core::dimension2du r = m_font->getDimension(string_max_time.c_str());
    m_width_finish_time = r.Width;

    // Top pixel where to display text
    m_top = table_area->m_y;

    // Height of the result display
    unsigned int height = table_area->m_h;

    // Setup different timing information for the different phases
    // -----------------------------------------------------------
    // How much time between consecutive rows
    m_time_between_rows = 0.1f;

    // How long it takes for one line to scroll from right to left
    m_time_single_scroll = 0.2f;

    // Time to rotate the entries to the proper GP position.
    m_time_rotation = 1.0f;

    // The time the first phase is being displayed: add the start time
    // of the last kart to the duration of the scroll plus some time
    // of rest before the next phase starts
    m_extra_scroll_time = 1.0f;
    m_time_overall_scroll = (num_karts - 1)*m_time_between_rows
        + m_time_single_scroll + m_extra_scroll_time;

    // The time to increase the number of points.
    m_time_for_points = 2.0f;

    // Determine text height
    r = m_font->getDimension(L"Y");
    m_distance_between_rows = (int)(1.5f*r.Height);
    m_distance_between_meta_rows = m_distance_between_rows;
    
    // If there are too many highscores, reduce size between rows
    Highscores* scores = World::getWorld()->getHighscores();
    if (scores != NULL &&
        scores->getNumberEntries() * m_distance_between_meta_rows > height * 0.5f)
        m_distance_between_meta_rows *= 0.8f;

    // If there are too many karts, reduce size between rows
    if (m_distance_between_rows * num_karts > height)
        m_distance_between_rows = height / num_karts;

    m_width_icon = std::min((int)(table_area->m_h / num_karts),
                                   GUIEngine::getFontHeight());

    m_width_column_space = 10;

    // Determine width of new points column

    //m_font->setMonospaceDigits(true);
    core::dimension2du r_new_p = m_font->getDimension(L"+99");

    m_width_new_points = r_new_p.Width;

    // Determine width of overall points column
    core::dimension2du r_all_p = m_font->getDimension(L"999");
    //m_font->setMonospaceDigits(false);

    m_width_all_points = r_all_p.Width;

    m_table_width = m_width_icon + m_width_column_space + m_width_kart_name;

    if (!RaceManager::get()->isFollowMode())
        m_table_width += m_width_finish_time + m_width_column_space;

    // Only in GP mode are the points displayed.
    if (active_gp)
        m_table_width += m_width_new_points + m_width_all_points
            + 2 * m_width_column_space;

    m_leftmost_column = table_area->m_x;
}   // determineTableLayout

//-----------------------------------------------------------------------------
/** This function is called when one of the player presses 'fire'. The next
 *  phase of the animation will be displayed. E.g.
 *  in a GP: pressing fire while/after showing the latest race result will
 *           start the animation for the current GP result
 *  in a normal race: when pressing fire while an animation is played,
 *           start the menu showing 'rerun, new race, back to main' etc.
 */
void RaceResultGUI::nextPhase()
{
    // This will trigger the next phase in the next render call.
    m_timer = 9999;
}   // nextPhase

//-----------------------------------------------------------------------------
/** If escape is pressed, don't do the default option (close the screen), but
 *  advance to the next animation phase.
 */
bool RaceResultGUI::onEscapePressed()
{
    nextPhase();
    return false;   // indicates 'do not close'
}   // onEscapePressed

//-----------------------------------------------------------------------------
/** This is called before an event is sent to a widget. Since in this case
 *  no widget is active, the event would be lost, so we act on fire events
 *  here and trigger the next phase.
 */
GUIEngine::EventPropagation RaceResultGUI::filterActions(PlayerAction action,
    int deviceID, const unsigned int value, Input::InputType type, int playerId)
{
    if (action != PA_FIRE) return GUIEngine::EVENT_LET;

    // If the buttons are already visible, let the event go through since
    // it will be triggering eventCallback where this is handles.

    if (m_animation_state == RR_WAIT_TILL_END) return GUIEngine::EVENT_LET;

    nextPhase();
    return GUIEngine::EVENT_BLOCK;
}   // filterActions

//-----------------------------------------------------------------------------
/** Called once a frame */
void RaceResultGUI::onUpdate(float dt)
{
    // When the finish sound has been played, start the race over music.
    if (!m_started_race_over_music &&
        m_finish_sound && m_finish_sound->getStatus() != SFXBase::SFX_PLAYING)
    {
        try
        {
            // This call is done once each frame, but startMusic() is cheap
            // if the music is already playing.
            music_manager->startMusic(m_race_over_music);
            m_started_race_over_music = true;
        }
        catch (std::exception& e)
        {
            Log::error("RaceResultGUI", "Exception caught when "
                "trying to load music: %s", e.what());
        }
    }
}   // onUpdate

//-----------------------------------------------------------------------------
/** Called once a frame, this now triggers the rendering of the actual
 *  race result gui.
 */
void RaceResultGUI::onDraw(float dt)
{
    renderGlobal(dt);
}   // onDraw

//-----------------------------------------------------------------------------
/** Render all global parts of the race gui, i.e. things that are only
 *  displayed once even in splitscreen.
 *  \param dt Timestep sized.
 */
void RaceResultGUI::renderGlobal(float dt)
{
    m_timer += dt;
    assert(World::getWorld()->getPhase() == WorldStatus::RESULT_DISPLAY_PHASE);
    unsigned int num_karts = (unsigned int)m_all_row_infos.size();
    float time_overall_scroll = m_time_overall_scroll;
    // TODO after 1.5: Avoid the point increase being too slow for low point amounts
    // float time_for_points = std::min(0.3f + 0.2f*m_most_points, m_time_for_points);
    float time_for_points = m_time_for_points;

    // First: Update the finite state machine
    // ======================================
    switch (m_animation_state)
    {
    case RR_INIT:
        for (unsigned int i = 0; i < num_karts; i++)
        {
            RowInfo *ri = &(m_all_row_infos[i]);
            ri->m_start_at = m_time_between_rows * i;
            ri->m_x_pos = (float)UserConfigParams::m_width;
            ri->m_y_pos = (float)(m_top + i*m_distance_between_rows);
        }
        m_animation_state = RR_RACE_RESULT;
        break;
    case RR_RACE_RESULT:
        // GP mode has a continue button so no extra time is needed
        if (RaceManager::get()->getMajorMode() ==
            RaceManager::MAJOR_MODE_GRAND_PRIX)
            time_overall_scroll -= m_extra_scroll_time;
        if (m_timer > time_overall_scroll)
        {
            // Make sure that all lines are aligned to the left
            // (in case that the animation was skipped).
            for (unsigned int i = 0; i < num_karts; i++)
            {
                RowInfo *ri = &(m_all_row_infos[i]);
                ri->m_x_pos = (float)m_leftmost_column;
            }
            if (RaceManager::get()->getMajorMode() !=
                RaceManager::MAJOR_MODE_GRAND_PRIX)
            {
                m_animation_state = RR_WAIT_TILL_END;
                enableAllButtons();
                break;
            }

            m_animation_state = RR_WAITING_GP_RESULT;
            std::vector<RowInfo> prev_infos = m_all_row_infos;
            determineGPLayout();
            m_all_row_info_waiting = m_all_row_infos;
            m_all_row_infos = prev_infos;
            GUIEngine::IconButtonWidget *middle = getWidget<GUIEngine::IconButtonWidget>("middle");
            GUIEngine::RibbonWidget *operations = getWidget<GUIEngine::RibbonWidget>("operations");
            operations->setActive(true);
            operations->setFocusForPlayer(PLAYER_ID_GAME_MASTER);
            middle->setLabel(_("Continue"));
            middle->setImage("gui/icons/green_check.png");
            middle->setVisible(true);
            operations->select("middle", PLAYER_ID_GAME_MASTER);
        }
        break;
    case RR_WAITING_GP_RESULT:
        break;
    case RR_OLD_GP_RESULTS:
        if (m_timer > m_time_overall_scroll)
        {
            m_animation_state = RR_INCREASE_POINTS;
            m_timer = 0;
            for (unsigned int i = 0; i < num_karts; i++)
            {
                RowInfo *ri = &(m_all_row_infos[i]);
                ri->m_x_pos = (float)m_leftmost_column;
            }
        }
        break;
    case RR_INCREASE_POINTS:
        // Have one second delay before the resorting starts.
        if (m_timer > 1 + time_for_points)
        {
            m_animation_state = RR_RESORT_TABLE;
            if (m_gp_position_was_changed)
                m_timer = 0;
            else
                // This causes the phase to go to RESORT_TABLE once, and then
                // immediately wait till end. This has the advantage that any
                // phase change settings will be processed properly.
                m_timer = m_time_rotation + 1;
            // Make the new row permanent; necessary in case
            // that the animation is skipped.
            for (unsigned int i = 0; i < num_karts; i++)
            {
                RowInfo *ri = &(m_all_row_infos[i]);
                ri->m_new_points = 0;
                ri->m_current_displayed_points =
                    (float)ri->m_new_overall_points;
            }

        }
        break;
    case RR_RESORT_TABLE:
        if (m_timer > m_time_rotation)
        {
            m_animation_state = RR_WAIT_TILL_END;
            // Make the new row permanent.
            for (unsigned int i = 0; i < num_karts; i++)
            {
                RowInfo *ri = &(m_all_row_infos[i]);
                ri->m_y_pos = ri->m_centre_point - ri->m_radius;
            }
            enableAllButtons();
        }
        break;
    case RR_WAIT_TILL_END:
        if (RaceManager::get()->getMajorMode() == RaceManager::MAJOR_MODE_GRAND_PRIX)
            displayGPProgress();
        if (m_timer - m_time_rotation > 1.0f &&
            dynamic_cast<DemoWorld*>(World::getWorld()))
        {
            RaceManager::get()->exitRace();
            StateManager::get()->resetAndGoToScreen(MainMenuScreen::getInstance());
        }
        break;
    }   // switch

    // Second phase: update X and Y positions for the various animations
    // =================================================================
    float v = 0.9f*UserConfigParams::m_width / m_time_single_scroll;
    if (RaceManager::get()->isSoccerMode())
    {
        displaySoccerResults();
    }
    else if (RaceManager::get()->isCTFMode())
    {
        displayCTFResults();
    }
    else if (RaceManager::get()->isBenchmarking())
    {
        if(!UserConfigParams::m_benchmark)
        {
            displayBenchmarkSummary();
        }
        else
        {
            // Benchmark requested from CLI, write to file and exit
            profiler.writeToFile();
            main_loop->requestAbort();
        }
    }
    else
    {
        for (unsigned int i = 0; i < m_all_row_infos.size(); i++)
        {
            RowInfo *ri = &(m_all_row_infos[i]);
            float x = ri->m_x_pos;
            float y = ri->m_y_pos;
            switch (m_animation_state)
            {
                // Both states use the same scrolling:
            case RR_INIT: break;   // Remove compiler warning
            case RR_RACE_RESULT:
            case RR_WAITING_GP_RESULT:
            case RR_OLD_GP_RESULTS:
                if (m_timer > ri->m_start_at)
                {   // if active
                    ri->m_x_pos -= dt*v;
                    if (ri->m_x_pos < m_leftmost_column)
                        ri->m_x_pos = (float)m_leftmost_column;
                    x = ri->m_x_pos;
                }
                break;
            case RR_INCREASE_POINTS:
            {
#ifndef NDEBUG
                WorldWithRank *wwr = dynamic_cast<WorldWithRank*>(World::getWorld());
#endif
                assert(wwr);
                ri->m_current_displayed_points += dt * m_most_points / time_for_points;
                if (ri->m_current_displayed_points > ri->m_new_overall_points)
                {
                    ri->m_current_displayed_points =
                        (float)ri->m_new_overall_points;
                }
                ri->m_new_points -= dt * m_most_points / time_for_points;
                if (ri->m_new_points < 0)
                    ri->m_new_points = 0;
                break;
            }
            case RR_RESORT_TABLE:
                x = ri->m_x_pos
                    - ri->m_radius*sinf(m_timer / m_time_rotation*M_PI);
                y = ri->m_centre_point
                    + ri->m_radius*cosf(m_timer / m_time_rotation*M_PI);
                break;
            case RR_WAIT_TILL_END:
                break;
            }   // switch
            displayOneEntry((unsigned int)x, (unsigned int)y, i, true);
        }   // for i
    }

    // Display highscores, lap and difficulty info, challenge status
    if (RaceManager::get()->getMajorMode() != RaceManager::MAJOR_MODE_GRAND_PRIX ||
        m_animation_state == RR_WAITING_GP_RESULT)
    {
        displayPostRaceInfo();
    }
}   // renderGlobal

//-----------------------------------------------------------------------------
/** Determine the layout and fields for the GP table based on the previous
 *  GP results.
 */
void RaceResultGUI::determineGPLayout()
{
    unsigned int num_karts = RaceManager::get()->getNumberOfKarts();
    std::vector<int> old_rank(num_karts, 0);

    int time_precision = RaceManager::get()->currentModeTimePrecision();

    float max_time = 0;
    /* Compute highest overall time to know if hours should be displayed */
    for (unsigned int kart_id = 0; kart_id < num_karts; kart_id++)
    {
        max_time = std::max(RaceManager::get()->getOverallTime(kart_id), max_time);
    }

    m_most_points = 0.;
    for (unsigned int kart_id = 0; kart_id < num_karts; kart_id++)
    {
        int rank = RaceManager::get()->getKartGPRank(kart_id);
        // In case of FTL mode: ignore the leader
        if (rank < 0) continue;
        old_rank[kart_id] = rank;
        const AbstractKart *kart = World::getWorld()->getKart(kart_id);
        RowInfo *ri = &(m_all_row_infos[rank]);
        ri->m_kart_icon =
            kart->getKartProperties()->getIconMaterial()->getTexture();
        ri->m_is_player_kart = kart->getController()->isLocalPlayerController();
        ri->m_kart_name = kart->getController()->getName();
        if (RaceManager::get()->getKartGlobalPlayerId(kart->getWorldKartId()) > -1)
        {
            const core::stringw& flag = StringUtils::getCountryFlag(
                RaceManager::get()->getKartInfo(kart->getWorldKartId()).getCountryCode());
            if (!flag.empty())
            {
                ri->m_kart_name += L" ";
                ri->m_kart_name += flag;
            }
        }
        ri->m_kart_color = RaceManager::get()->getKartColor(kart_id);
        // In FTL karts do have a time, which is shown even when the kart
        // is eliminated
        if (kart->isEliminated() && !(RaceManager::get()->isFollowMode()))
        {
            ri->m_finish_time_string = core::stringw(_("Eliminated"));
        }
        else
        {
            float time = RaceManager::get()->getOverallTime(kart_id);
            ri->m_finish_time_string
                = StringUtils::timeToString(time, time_precision, true, /*display hours*/ (max_time > 3599.99f)).c_str();
        }
        ri->m_start_at = m_time_between_rows * rank;
        ri->m_x_pos = (float)UserConfigParams::m_width;
        ri->m_y_pos = (float)(m_top + rank*m_distance_between_rows);
        int p = RaceManager::get()->getKartPrevScore(kart_id);
        ri->m_current_displayed_points = (float)p;
    }

    // Now update the GP ranks, and determine the new position
    // -------------------------------------------------------
    RaceManager::get()->computeGPRanks();
    m_gp_position_was_changed = false;
    for (unsigned int i = 0; i < num_karts; i++)
    {
        int j = old_rank[i];
        int gp_position = RaceManager::get()->getKartGPRank(i);
        m_gp_position_was_changed |= j != gp_position;
        RowInfo *ri = &(m_all_row_infos[j]);
        ri->m_radius = (j - gp_position)*(int)m_distance_between_rows*0.5f;
        ri->m_centre_point = m_top + (gp_position + j)*m_distance_between_rows*0.5f;
        int p = RaceManager::get()->getKartScore(i);
        ri->m_new_overall_points = p;
        ri->m_new_points = ri->m_new_overall_points - ri->m_current_displayed_points;
        m_most_points = std::max(m_most_points, ri->m_new_points);
        ri->m_new_gp_rank = gp_position;
        ri->m_laps = World::getWorld()->getFinishedLapsOfKart(i);
    }   // i < num_karts
}   // determineGPLayout

//-----------------------------------------------------------------------------
/** Displays the race results for a single kart.
 *  \param n Index of the kart to be displayed.
 *  \param display_points True if GP points should be displayed, too
 */
void RaceResultGUI::displayOneEntry(unsigned int x, unsigned int y,
    unsigned int n, bool display_points)
{
    RowInfo *ri = &(m_all_row_infos[n]);
    video::SColor color = ri->m_is_player_kart
        ? video::SColor(255, 255, 0, 0)
        : video::SColor(255, 255, 255, 255);

    unsigned int current_x = x;

    // Draw rank order
    // (only when num. of karts >=10 )
    if (RaceManager::get()->getMinorMode() != RaceManager::MINOR_MODE_FREE_FOR_ALL &&
        !ri->m_finish_time_string.empty() &&
        RaceManager::get()->getNumberOfKarts() >= 10)
    {
        int rankNo = (
            RaceManager::get()->getMajorMode()==RaceManager::MAJOR_MODE_GRAND_PRIX &&
            m_animation_state >= RR_RESORT_TABLE
                ? ri->m_new_gp_rank
                : n
        ) + 1;

        int pos_rank_width = m_font->getDimension(core::stringw(rankNo).c_str()).Width;
        core::recti pos_rank(current_x, y, pos_rank_width, m_distance_between_rows);
        m_font->draw(core::stringw(rankNo), pos_rank, color);
        current_x += 48;
    }

    // Draw kart color circle if kart has custom color
    video::ITexture* icons_frame = irr_driver->getTexture("icons-frame.png");
    if (ri->m_kart_color > 0.0)
    {
        const video::SColorHSL kart_colorHSL(ri->m_kart_color * 360.0, 80.0, 50.0);
        video::SColorf kart_colorf;
        kart_colorHSL.toRGB(kart_colorf);
        const video::SColor kart_color = kart_colorf.toSColor();
        const video::SColor colors[4] = {kart_color, kart_color, kart_color, kart_color};
        const core::recti source_rect(core::vector2di(0, 0), icons_frame->getSize());
        // make frame bigger than icon to make color visible for all cases
        const int extra_width = std::max((unsigned int)5, m_width_icon / 8);
        core::recti dest_rect(current_x - extra_width, y - extra_width,
            current_x + m_width_icon + extra_width, y + m_width_icon + extra_width);
        draw2DImage(icons_frame, dest_rect, source_rect, NULL, colors, true);
    }
    // First draw the icon
    // -------------------
    if (ri->m_kart_icon)
    {
        core::recti source_rect(core::vector2di(0, 0),
            ri->m_kart_icon->getSize());
        core::recti dest_rect(current_x, y,
            current_x + m_width_icon, y + m_width_icon);
        draw2DImage(ri->m_kart_icon, dest_rect,
            source_rect, NULL, NULL,
            true);
    }

    current_x += m_width_icon + m_width_column_space;

    // Draw the name
    // -------------

    core::recti pos_name(current_x, y,
        current_x + m_width_kart_name, y + m_distance_between_rows);
    m_font->draw(ri->m_kart_name, pos_name, color, false, false, NULL,
        true /* ignoreRTL */);
    current_x += m_width_kart_name + m_width_column_space;

    if (RaceManager::get()->isLapTrialMode())
    {
        core::recti pos_laps = core::recti(current_x, y, current_x + 100, y + 10);
        m_font->draw(irr::core::stringw(ri->m_laps), pos_laps, color, false, false,
            NULL, true /* ignoreRTL */);
    }
    else
    {
        core::recti dest_rect = core::recti(current_x, y, current_x + 100, y + 10);
        m_font->draw(ri->m_finish_time_string, dest_rect, color, false, false,
            NULL, true /* ignoreRTL */);
        current_x += m_width_finish_time + m_width_column_space;
    }
    

    current_x += 100 + m_width_column_space;

    // Only display points in GP mode and when the GP results are displayed.
    // =====================================================================
    if (RaceManager::get()->getMajorMode() == RaceManager::MAJOR_MODE_GRAND_PRIX &&
        m_animation_state != RR_RACE_RESULT &&
        m_animation_state != RR_WAITING_GP_RESULT)
    {
        // Draw the new points
        // -------------------
        if (ri->m_new_points > 0)
        {
            core::recti dest_rect = core::recti(current_x, y,
                current_x + 100, y + 10);
            core::stringw point_string = core::stringw("+")
                + core::stringw((int)ri->m_new_points);
            // With mono-space digits space has the same width as each digit,
            // so we can simply fill up the string with spaces to get the
            // right aligned.
            while (point_string.size() < 3)
                point_string = core::stringw(" ") + point_string;
            m_font->draw(point_string, dest_rect, color, false, false, NULL,
                true /* ignoreRTL */);
        }
        current_x += m_width_new_points + m_width_column_space;

        // Draw the old_points plus increase value
        // ---------------------------------------
        core::recti dest_rect = core::recti(current_x, y, current_x + 100, y + 10);
        core::stringw point_inc_string =
            core::stringw((int)(ri->m_current_displayed_points));
        while (point_inc_string.size() < 3)
            point_inc_string = core::stringw(" ") + point_inc_string;
        m_font->draw(point_inc_string, dest_rect, color, false, false, NULL,
            true /* ignoreRTL */);
    }
}   // displayOneEntry

//-----------------------------------------------------------------------------
void RaceResultGUI::displaySoccerResults()
{
    //Draw win text
    core::stringw result_text;
    static video::SColor color = video::SColor(255, 255, 255, 255);
    gui::IGUIFont* font = GUIEngine::getTitleFont();
    int team_icon_height = font->getDimension(L"A").Height * 1.5f; // the size of team icon
    int current_x = UserConfigParams::m_width / 2;
    RowInfo *ri = &(m_all_row_infos[0]);
    int current_y = (int)ri->m_y_pos;
    SoccerWorld* sw = (SoccerWorld*)World::getWorld();
    const int red_score = sw->getScore(KART_TEAM_RED);
    const int blue_score = sw->getScore(KART_TEAM_BLUE);

    if (red_score > blue_score)
        result_text = _("Red Team Wins");
    else if (blue_score > red_score)
        result_text = _("Blue Team Wins");
    else //Cannot really happen now. Only in time limited matches.
        result_text = _("It's a draw");

    core::rect<s32> pos(current_x, current_y, current_x, current_y);
    font->draw(result_text.c_str(), pos, color, true, true);

    core::dimension2du rect = font->getDimension(result_text.c_str());

    //Draw team scores:
    current_y += rect.Height;
    current_x /= 2;
    irr::video::ITexture* red_icon  = irr_driver->getTexture(FileManager::GUI_ICON, "soccer_ball_red.png");
    irr::video::ITexture* blue_icon = irr_driver->getTexture(FileManager::GUI_ICON, "soccer_ball_blue.png");

    int team_icon_width = team_icon_height * (red_icon->getSize().Width / red_icon->getSize().Height);
    core::recti source_rect(core::vector2di(0, 0), red_icon->getSize());
    current_x -= team_icon_width/2;
    core::recti dest_rect(current_x, current_y, current_x + team_icon_width,
        current_y + team_icon_height);
    draw2DImage(red_icon, dest_rect, source_rect,
        NULL, NULL, true);
    current_x += UserConfigParams::m_width / 2;
    dest_rect = core::recti(current_x, current_y, current_x + team_icon_width,
        current_y + team_icon_height);
    draw2DImage(blue_icon, dest_rect, source_rect,
        NULL, NULL, true);

    result_text = StringUtils::toWString(blue_score);
    rect = font->getDimension(result_text.c_str());
    current_x += team_icon_height / 2;
    current_y += team_icon_height + rect.Height / 4;
    pos = core::rect<s32>(current_x, current_y, current_x, current_y);
    font->draw(result_text.c_str(), pos, color, true, false);

    current_x -= UserConfigParams::m_width / 2;
    result_text = StringUtils::toWString(red_score);
    pos = core::rect<s32>(current_x, current_y, current_x, current_y);
    font->draw(result_text.c_str(), pos, color, true, false);

    int center_x = UserConfigParams::m_width / 2;
    pos = core::rect<s32>(center_x, current_y, center_x, current_y);
    font->draw("-", pos, color, true, false);

    // Draw the scorers for each team
    current_y += (3 * rect.Height) / 4;

    if (!m_has_set_goal_lists)
    {
        setGoalList(KART_TEAM_RED);
        setGoalList(KART_TEAM_BLUE);
        m_has_set_goal_lists = true;
    }

    positionGoalList(KART_TEAM_RED, current_y);
    positionGoalList(KART_TEAM_BLUE,current_y);
} // displaySoccerResults

//-----------------------------------------------------------------------------
/** Prepares the goal lists for a team.
 *  \param team The team for which to make the goal list.
 *  \param x Left limit of the scorers lists (both blue and red)
 *  \param y Top limit of the scorers lists
 *  \param height Maximum y of the table area */
void RaceResultGUI::setGoalList(KartTeam team)
{
    GUIEngine::ListWidget* goal_list = new GUIEngine::ListWidget();

    if (team == KART_TEAM_RED)
        m_red_goal_list = goal_list;
    else
        m_blue_goal_list = goal_list;

    manualAddWidget(goal_list);
    goal_list->add();
    goal_list->clear();
    goal_list->clearColumns();
    goal_list->setActive(false); // Prevent selection
    goal_list->setIcons(m_icon_bank);
    goal_list->setLineHeightScale(0.9f);

    core::stringw scorer_text;
    core::stringw goal_time;
    SoccerWorld* sw = (SoccerWorld*)World::getWorld();
    std::vector<SoccerWorld::ScorerData> scorers = sw->getScorers(team);

    for (unsigned int i = 0; i < scorers.size(); i++)
    {
        const bool own_goal = !(scorers.at(i).m_correct_goal);

        scorer_text = scorers.at(i).m_player;
        if (scorers.at(i).m_handicap_level == HANDICAP_MEDIUM)
            scorer_text = _("%s (handicapped)", scorer_text);

        if (own_goal)
        {
            scorer_text.append(" ");
            //I18N: indicates a player that scored in their own goal in result screen
            scorer_text.append(_("(Own Goal)"));
        }
        if (!scorers.at(i).m_country_code.empty())
        {
            scorer_text += " ";
            scorer_text += StringUtils::getCountryFlag(scorers.at(i).m_country_code);
        }

        goal_time = StringUtils::timeToString(scorers.at(i).m_time).c_str();

        int kart_icon = -1;

        for(unsigned int j=0; j < kart_properties_manager->getNumberOfKarts(); j++)
        {
            const KartProperties* prop = kart_properties_manager->getKartById(j);
            if (scorers.at(i).m_kart == prop->getIdent())
            {
                kart_icon = j;
                break;
            }
        }

        // This may happen online when other players are using
        // an addon kart that is not present locally
        if (kart_icon == -1)
            kart_icon = m_icon_default_kart;

        std::vector<GUIEngine::ListWidget::ListCell> row;

        row.push_back(GUIEngine::ListWidget::ListCell(goal_time, -1 /* icon */, 3, false /* center */));
        row.push_back(GUIEngine::ListWidget::ListCell("", kart_icon, 1, false /* center */));
        row.push_back(GUIEngine::ListWidget::ListCell(scorer_text, -1 /* icon */, 4, false /* center */));

        goal_list->addItem(StringUtils::toString(i), row);
        if (own_goal)
            goal_list->markItemRed(i);
    } // for scorers.size()
}   // setGoalList

void RaceResultGUI::positionGoalList(KartTeam team, int starting_y)
{
    GUIEngine::ListWidget* goal_list = (team == KART_TEAM_RED) ? m_red_goal_list
                                                               : m_blue_goal_list;
    // Position the list widget in the result table
    GUIEngine::Widget *table_area = getWidget("result-table");
    int horizontal_margin = table_area->m_w / 36;
    int left_limit = table_area->m_x + horizontal_margin;
    if (team == KART_TEAM_BLUE)
        left_limit += table_area->m_w / 2;
    int list_width = (table_area->m_w / 2) - 2 * horizontal_margin;
    int vertical_margin = table_area->m_h / 60;
    int list_height = table_area->m_h + table_area->m_y - starting_y - (2 * vertical_margin);
    goal_list->move(left_limit, starting_y + vertical_margin,
                    list_width, list_height);
}

//-----------------------------------------------------------------------------

void RaceResultGUI::clearHighscores()
{
    m_highscore_rank = 0;
}   // clearHighscores

//-----------------------------------------------------------------------------

void RaceResultGUI::setHighscore(int rank)
{
    m_highscore_rank = rank;
}   // setHighscore

// ----------------------------------------------------------------------------
void RaceResultGUI::enableGPProgress()
{
    if (RaceManager::get()->getMajorMode() == RaceManager::MAJOR_MODE_GRAND_PRIX)
    {
        GUIEngine::Widget* result_table = getWidget("result-table");
        assert(result_table != NULL);

        auto wit = m_gp_progress_widgets.begin();
        bool resize = !m_gp_progress_widgets.empty();
        int currentTrack = RaceManager::get()->getTrackNumber();
        int font_height = getFontHeight();
        int w = (int)(UserConfigParams::m_width*0.17);
        int x = (int)(result_table->m_x + result_table->m_w - w - 15);
        int y = (m_top + font_height + 5);

        //Current progress
        GUIEngine::LabelWidget* status_label = resize ?
            static_cast<GUIEngine::LabelWidget*>(*wit++) :
            new GUIEngine::LabelWidget();
        status_label->m_properties[GUIEngine::PROP_ID] = "status_label";
        status_label->m_properties[GUIEngine::PROP_TEXT_ALIGN] = "center";
        status_label->m_x = x;
        status_label->m_y = y;
        status_label->m_w = w;
        status_label->m_h = font_height;
        if (resize)
        {
            status_label->resize();
        }
        else
        {
            status_label->add();
            status_label->setText(_("Track %i/%i", currentTrack + 1,
                RaceManager::get()->getGrandPrix().getNumberOfTracks()), true);
            addGPProgressWidget(status_label);
        }
        y = (status_label->m_y + status_label->m_h + 5);

        //Scroll up button
        GUIEngine::IconButtonWidget* up_button = resize ?
            static_cast<GUIEngine::IconButtonWidget*>(*wit++) :
            new GUIEngine::IconButtonWidget(
            GUIEngine::IconButtonWidget::SCALE_MODE_KEEP_CUSTOM_ASPECT_RATIO,
            false, false, GUIEngine::IconButtonWidget::ICON_PATH_TYPE_ABSOLUTE);
        up_button->m_properties[GUIEngine::PROP_ID] = "up_button";
        up_button->m_x = x;
        up_button->m_y = y;
        up_button->m_w = w;
        up_button->m_h = font_height;
        if (resize)
        {
            up_button->resize();
        }
        else
        {
            up_button->add();
            up_button->setImage(file_manager->getAsset(FileManager::GUI_ICON, "scroll_up.png"));
            addGPProgressWidget(up_button);
        }
        y = (up_button->m_y + up_button->m_h + SSHOT_SEPARATION);

        //Track screenshots and labels
        int n_sshot = 1;
        for (int i = m_start_track; i < m_end_track; i++)
        {
            //Screenshot
            GUIEngine::IconButtonWidget* screenshot_widget = resize ?
                static_cast<GUIEngine::IconButtonWidget*>(*wit++) :
                new GUIEngine::IconButtonWidget(
                    GUIEngine::IconButtonWidget::
                    SCALE_MODE_KEEP_CUSTOM_ASPECT_RATIO,
                    false, false,
                    GUIEngine::IconButtonWidget::ICON_PATH_TYPE_ABSOLUTE);
            screenshot_widget->setCustomAspectRatio(4.0f / 3.0f);
            screenshot_widget->m_x = x;
            screenshot_widget->m_y = y;
            screenshot_widget->m_w = w;
            screenshot_widget->m_h = m_sshot_height;
            screenshot_widget->m_properties[GUIEngine::PROP_ID] =
                ("sshot_" + StringUtils::toString(n_sshot));
            if (resize)
            {
                screenshot_widget->resize();
            }
            else
            {
                screenshot_widget->add();
                addGPProgressWidget(screenshot_widget);
            }

            //Label
            GUIEngine::LabelWidget* sshot_label = resize ?
                static_cast<GUIEngine::LabelWidget*>(*wit++) :
                new GUIEngine::LabelWidget();
            sshot_label->m_properties[GUIEngine::PROP_ID] =
                ("sshot_label_" + StringUtils::toString(n_sshot));
            sshot_label->m_properties[GUIEngine::PROP_TEXT_ALIGN] = "left";
            sshot_label->m_x = (x + w + 5);
            sshot_label->m_y = (y + (m_sshot_height / 2) - (font_height / 2));
            sshot_label->m_w = (w / 2);
            sshot_label->m_h = font_height;
            if (resize)
            {
                sshot_label->resize();
            }
            else
            {
                sshot_label->add();
                addGPProgressWidget(sshot_label);
            }

            y += (m_sshot_height + SSHOT_SEPARATION);
            n_sshot++;
        }   // for
        displayScreenShots();

        //Scroll down button
        GUIEngine::IconButtonWidget* down_button = resize ?
            static_cast<GUIEngine::IconButtonWidget*>(*wit++) :
            new GUIEngine::IconButtonWidget(
            GUIEngine::IconButtonWidget::SCALE_MODE_KEEP_CUSTOM_ASPECT_RATIO,
            false, false, GUIEngine::IconButtonWidget::ICON_PATH_TYPE_ABSOLUTE);
        down_button->m_properties[GUIEngine::PROP_ID] = "down_button";
        down_button->m_x = x;
        down_button->m_y = y;
        down_button->m_w = w;
        down_button->m_h = font_height;
        if (resize)
        {
            down_button->resize();
        }
        else
        {
            down_button->add();
            down_button->setImage(file_manager->getAsset(FileManager::GUI_ICON, "scroll_down.png"));
            addGPProgressWidget(down_button);
        }
    }   // if MAJOR_MODE_GRAND_PRIX)

}   // enableGPProgress

// ----------------------------------------------------------------------------
void RaceResultGUI::addGPProgressWidget(GUIEngine::Widget* widget)
{
    m_widgets.push_back(widget);
    m_gp_progress_widgets.push_back(widget);
} // addGPProgressWidget

// ----------------------------------------------------------------------------
void RaceResultGUI::displayGPProgress()
{
    core::stringw msg = _("Grand Prix progress:");

    GUIEngine::Widget* result_table = getWidget("result-table");
    assert(result_table != NULL);

    video::SColor color = video::SColor(255, 255, 0, 0);
    // 0.96 from stkgui
    core::recti dest_rect(
        result_table->m_x + result_table->m_w - m_font->getDimension(msg.c_str()).Width - 5,
        m_top, UserConfigParams::m_width * 0.96f,
        m_top + GUIEngine::getFontHeight());

    m_font->draw(msg, dest_rect, color, false, false, NULL, true);
}   // displayGPProgress

// ----------------------------------------------------------------------------
void RaceResultGUI::cleanupGPProgress()
{
    for (unsigned int i = 0; i < m_gp_progress_widgets.size(); i++)
        m_widgets.remove(m_gp_progress_widgets.get(i));
    m_gp_progress_widgets.clearAndDeleteAll();
}   // cleanupGPProgress

// ----------------------------------------------------------------------------
/** Manages the display of the post-race info located on the right-side of the
 * screen as applicable: highscores, laps, difficulty, best lap, challenge info
 * */
void RaceResultGUI::displayPostRaceInfo()
{
    // This happens in demo world
    if (!World::getWorld())
        return;

    int x = (int)(UserConfigParams::m_width*0.65f);
    int y = m_top;

    if (RaceManager::get()->isBenchmarking())
        return;

    Highscores *highscore = World::getWorld()->getHighscores();
    int size_esti = highscore ? highscore->getNumberEntries() + 1 : 1;

    if (!RaceManager::get()->isSoccerMode())
        size_esti += RaceManager::get()->modeHasLaps() ? 4 : 2;
    
    if (RaceManager::get()->raceWasStartedFromOverworld())
        size_esti += 3;
    
    int size_esti_real = size_esti * m_distance_between_meta_rows;

    int current_y = displayHighscores(x, y,
                        size_esti_real > UserConfigParams::m_height * 0.7f);

    // Display the number of laps, difficulty, and the best lap time if applicable
    if (!RaceManager::get()->isSoccerMode())
        current_y = displayLapDifficulty(x, current_y,
                        size_esti_real > UserConfigParams::m_height * 0.8f);

    // Display challenge result and goals
    if (RaceManager::get()->raceWasStartedFromOverworld())
        current_y = displayChallengeInfo(x, current_y,
                        size_esti_real > UserConfigParams::m_height * 0.85f);
} // displayPostRaceInfo

//-----------------------------------------------------------------------------
/** Displays the highscores, if applicable for this game mode. Returns the
 * bottom limit of the highscore display area, so that other elements can
 * be properly positioned vertically.
 *  \param x Left limit of the highscore display area
 *  \param y Top limit of the highscore display area */
int RaceResultGUI::displayHighscores(int x, int y, bool increase_density)
{
    Highscores* scores = World::getWorld()->getHighscores();

    // In some case, for example FTL, there will be no highscores
    if (scores == NULL)
        return y;

    video::SColor white_color = video::SColor(255, 255, 255, 255);
    int current_y = y;
    int time_precision = RaceManager::get()->currentModeTimePrecision();

    // First draw title
    GUIEngine::getFont()->draw(_("Highscores"),
        // 0.96 from stkgui
        core::recti(x, y, UserConfigParams::m_width * 0.96f, y + GUIEngine::getFontHeight()),
        white_color, false, false, NULL, true /* ignoreRTL */);

    std::string kart_name;
    irr::core::stringw player_name;

    const float SCORE_X_RATIO = 0.85f;
    int width_icon_adjusted = increase_density ? m_width_icon * 0.8f : m_width_icon;

    // Used to prevent excessively long names
    unsigned int max_width = (int)((float)UserConfigParams::m_width * (SCORE_X_RATIO - 0.65f))
                             - width_icon_adjusted - 20;

    float time;
    for (int i = 0; i < scores->getNumberEntries(); i++)
    {
        scores->getEntry(i, kart_name, player_name, &time);
        float width_ratio = (float)GUIEngine::getSmallFont()->getDimension(player_name.c_str()).Width / (float)max_width;
        unsigned int max_characters = 30;
        if (player_name.size() > max_characters || width_ratio >= 1.0f)
        {
            // Different parts of a name can have different width properties:
            // - We could assume all the characters are large, but that can waste a lot of space
            // - Instead, we do some extra computations to use more space while avoiding overflows
            find_length_start:
            int substring_test_length = (int)((float)player_name.size() / width_ratio);
            unsigned int max_substring_width = 0;
            for (unsigned int i=0; i<(player_name.size() - substring_test_length + 1); i++)
            {
                irr::core::stringw test_substring = player_name.subString(i, substring_test_length, false);
                max_substring_width = std::max(max_substring_width,
                                        GUIEngine::getSmallFont()->getDimension(test_substring.c_str()).Width);
            }
            float substring_overflow_factor = ((float)max_substring_width / (float)max_width);
            // If the initial estimate was really off, we refine our estimate
            if (substring_overflow_factor > 1.1f)
            {
                width_ratio *= substring_overflow_factor;
                goto find_length_start;
            }

            float overflow_factor = substring_overflow_factor * width_ratio * 1.01f;
            max_characters = (unsigned int)((float)player_name.size() / overflow_factor);
            int overflow_chars = player_name.size() - max_characters;

            // Add 1 to the divisor to ensure the last character is displayed, and add 2 for pauses
            int begin = (int(m_timer / 0.4f)) % (overflow_chars + 3) - 1;
            if (begin == -1) begin = 0; // Pause at the start
            if (begin == overflow_chars + 1) begin = overflow_chars; // Pause at the end

            player_name = player_name.subString(begin, max_characters, false);
        }

        video::SColor text_color = white_color;
        if (m_highscore_rank - 1 == i)
        {
            text_color = video::SColor(255, 255, 0, 0);
        }

        int current_x = x;
        current_y = y + m_distance_between_meta_rows
                      + (int)(i * m_distance_between_meta_rows
                                * (increase_density ? 0.8f : 1.0f));

        const KartProperties* prop = kart_properties_manager->getKart(kart_name);
        if (prop != NULL)
        {
            const std::string &icon_path = prop->getAbsoluteIconFile();
            video::ITexture* kart_icon_texture = irr_driver->getTexture(icon_path);

            if (kart_icon_texture != NULL)
            {
                core::recti source_rect(core::vector2di(0, 0),
                    kart_icon_texture->getSize());

                core::recti dest_rect(current_x, current_y,
                    current_x + width_icon_adjusted, current_y + width_icon_adjusted);

                draw2DImage(kart_icon_texture, dest_rect,
                    source_rect, NULL, NULL, true);

                current_x += width_icon_adjusted + m_width_column_space;
            }
        }

        // draw the player name
        GUIEngine::getSmallFont()->draw(player_name.c_str(),
            core::recti(current_x, current_y, current_x + 150, current_y + 10),
                text_color, false, false, NULL, true /* ignoreRTL */);

        current_x = (int)(UserConfigParams::m_width * SCORE_X_RATIO);

        // Finally draw the time
        std::string highscore_string;
        if (RaceManager::get()->isLapTrialMode())
            highscore_string = std::to_string(static_cast<int>(time));
        else
            highscore_string = StringUtils::timeToString(time, time_precision);
        GUIEngine::getSmallFont()->draw(highscore_string.c_str(),
            core::recti(current_x, current_y, current_x + 100, current_y + 10),
                text_color, false, false, NULL, true /* ignoreRTL */);
    } // for highscore entries

    return current_y;
} // displayHighscores

//-----------------------------------------------------------------------------
/** Displays the difficulty, the number of laps and the best lap time,
 * if applicable for this game mode. Returns the bottom limit of the display area,
 * so that other elements can be properly positioned vertically.
 *  \param x Left limit of the highscore display area
 *  \param y Top limit of the highscore display area */
int RaceResultGUI::displayLapDifficulty(int x, int y, bool increase_density)
{
    video::SColor white_color = video::SColor(255, 255, 255, 255);
    int current_y = y;
    int time_precision = RaceManager::get()->currentModeTimePrecision();

    irr::gui::ScalableFont *the_font = increase_density ? GUIEngine::getSmallFont() : GUIEngine::getFont();
    const int line_height = m_distance_between_meta_rows * 0.8f * (increase_density ? 0.8f : 1.0f);

    // display lap count
    if (RaceManager::get()->modeHasLaps())
    {
        core::stringw laps = _("Laps: %i", RaceManager::get()->getNumLaps());
        current_y += int(line_height * 1.6f);
        the_font->draw(laps,
            // 0.96 from stkgui
            core::recti(x, current_y, UserConfigParams::m_width * 0.96f, current_y + GUIEngine::getFontHeight()),
            white_color, false, false, nullptr, true);
    }

    // display difficulty
    core::stringw difficulty_name =
        RaceManager::get()->getDifficultyName(RaceManager::get()->getDifficulty());
    core::stringw difficulty_one;
    core::stringw difficulty_two;
    core::recti diff_ghost_one, diff_ghost_two;
    if (RaceManager::get()->hasGhostKarts() && ReplayPlay::get()->isSecondReplayEnabled())
    {
        WorldWithRank* wwr = dynamic_cast<WorldWithRank*>(World::getWorld());
        for (unsigned k = 0; k < wwr->getNumKarts(); k++)
        {
            GhostKart* gk = dynamic_cast<GhostKart*>(wwr->getKartAtPosition(k + 1));
            if (!gk)
                continue;
            const ReplayPlay::ReplayData& rd = gk->getReplayData();
            if (difficulty_one.empty())
            {
                difficulty_one = RaceManager::get()->getDifficultyName((RaceManager::Difficulty)rd.m_difficulty);
                core::dimension2d<u32> dim_1 = the_font->getDimension(difficulty_one.c_str());
                RowInfo* ri_1 = &(m_all_row_infos[k]);
                diff_ghost_one.UpperLeftCorner.X = ri_1->m_x_pos + m_width_icon + m_width_kart_name + m_width_finish_time + m_width_column_space + 20;
                diff_ghost_one.UpperLeftCorner.Y = ri_1->m_y_pos;
                diff_ghost_one.LowerRightCorner.X = diff_ghost_one.UpperLeftCorner.X + dim_1.Width;
                diff_ghost_one.LowerRightCorner.Y = diff_ghost_one.UpperLeftCorner.Y + dim_1.Height;
            }
            else if (difficulty_two.empty())
            {
                difficulty_two = RaceManager::get()->getDifficultyName((RaceManager::Difficulty)rd.m_difficulty);
                core::dimension2d<u32> dim_2 = the_font->getDimension(difficulty_two.c_str());
                RowInfo* ri_2 = &(m_all_row_infos[k]);
                diff_ghost_two.UpperLeftCorner.X = ri_2->m_x_pos + m_width_icon + m_width_kart_name + m_width_finish_time + m_width_column_space + 20;
                diff_ghost_two.UpperLeftCorner.Y = ri_2->m_y_pos;
                diff_ghost_two.LowerRightCorner.X = diff_ghost_two.UpperLeftCorner.X + dim_2.Width;
                diff_ghost_two.LowerRightCorner.Y = diff_ghost_two.UpperLeftCorner.Y + dim_2.Height;
            }
        }
        if (difficulty_one != difficulty_two)
            difficulty_name = difficulty_one + L" / " + difficulty_two;
        else
            difficulty_name = difficulty_one;

        // Left side difficulty display
        the_font->draw(difficulty_one, diff_ghost_one, video::SColor(255, 255, 255, 255), false, false, nullptr, true);
        the_font->draw(difficulty_two, diff_ghost_two, video::SColor(255, 255, 255, 255), false, false, nullptr, true);
    }
    core::stringw difficulty_string = _("Difficulty: %s", difficulty_name);
    current_y += line_height;
    the_font->draw(difficulty_string,
        // 0.96 from stkgui
        core::recti(x, current_y, UserConfigParams::m_width * 0.96f, current_y + GUIEngine::getFontHeight()),
        white_color, false, false, nullptr, true);

    // show fastest lap
    if (RaceManager::get()->modeHasLaps())
    {
        float best_lap_time = static_cast<LinearWorld*>(World::getWorld())->getFastestLap();
        // The fastest lap ticks is set to INT_MAX, so the best_lap_time will be
        // very high when none has been set yet.
        if (best_lap_time <= 3600.0)
        {
            core::stringw best_lap_string = _("Best lap time: %s",
                StringUtils::timeToString(best_lap_time, time_precision).c_str());
            current_y += line_height;
            the_font->draw(best_lap_string,
                // 0.96 from stkgui
                core::recti(x, current_y, UserConfigParams::m_width * 0.96f, current_y + GUIEngine::getFontHeight()),
                white_color, false, false, nullptr, true);

            core::stringw best_lap_by = dynamic_cast<LinearWorld*>(World::getWorld())->getFastestLapKartName();

            if (best_lap_by != "")
            {
                //I18N: is used to indicate who has the bast laptime (best laptime "by kart_name")
                core::stringw best_lap_by_string = _("by %s", best_lap_by);
                // Make it closer to the above line
                current_y += int(line_height * 0.8f);
                the_font->draw(best_lap_by_string,
                    // 0.96 from stkgui
                    core::recti(x, current_y, UserConfigParams::m_width * 0.96f, current_y + GUIEngine::getFontHeight()),
                    white_color, false, false,
                    nullptr, true);
            }
        }
    }   // if mode has laps

    return current_y;
} // displayLapDifficulty

//-----------------------------------------------------------------------------
/** Displays the result of the challenge and the status of the different
 * goals associated with the challenge. Also notify the user if the
 * "best while slower" requirements have been met.
 *  \param x Left limit of the highscore display area
 *  \param y Top limit of the highscore display area */
int RaceResultGUI::displayChallengeInfo(int x, int y, bool increase_density)
{
    int current_y = y;
    bool is_gp = (RaceManager::get()->getMajorMode() == RaceManager::MAJOR_MODE_GRAND_PRIX);

    // If this is a GP challenge, challenge info is only displayed after the last race
    if (is_gp && RaceManager::get()->getTrackNumber() + 1 != RaceManager::get()->getNumOfTracks())
        return current_y;

    // Display challenge result and goals
    const ChallengeStatus* c_stat = PlayerManager::getCurrentPlayer()->getCurrentChallengeStatus();
    if (!c_stat)
        return current_y;
    const ChallengeData* c_data = c_stat->getData();
    if (!c_data)
        return current_y;
    RaceManager::Difficulty difficulty = RaceManager::get()->getDifficulty();
    video::SColor win_color = video::SColor(255, 0, 255, 0);
    video::SColor gp_neutral_color = video::SColor(255, 255, 255, 0);
    video::SColor lose_color = video::SColor(255, 255, 0, 0);
    video::SColor special_color = video::SColor(255, 0, 255, 255);
    AbstractKart* kart = World::getWorld()->getPlayerKart(0);
    bool lose_all = false;
    bool position_passed = false;
    bool time_passed = false;
    bool energy_passed = false;
    bool lower_rank_gp = false;

    if (is_gp)
    {
        // GP has no best while slower
        lose_all = true;

        if (c_data->isGPFulfilled() != ChallengeData::GP_NONE)
        {
            // If the player is first overall
            if (RaceManager::get()->getLocalPlayerGPRank(0) == 0)
                position_passed = true;
            else
                lower_rank_gp = true;
            time_passed = true;
            energy_passed = true;
        }
    }
    else
    {
        if (kart->isEliminated())
            lose_all = true;
        position_passed = (kart->getPosition() <= c_data->getMaxPosition(difficulty) && lose_all == false)
                        || c_data->getMaxPosition(difficulty) == -1;
        time_passed = (kart->getFinishTime() <= c_data->getTimeRequirement(difficulty) && lose_all == false)
                        || c_data->getTimeRequirement(difficulty) <= 0.0f;
        energy_passed = (kart->getEnergy() >= c_data->getEnergy(difficulty) && lose_all == false)
                        || c_data->getEnergy(difficulty) <= 0;
    }

    bool all_passed = position_passed && time_passed && energy_passed;

    core::stringw text_string = all_passed ? _("You completed the challenge!") : _("You failed the challenge!");
    video::SColor text_color = all_passed    ? win_color :
                               lower_rank_gp ? gp_neutral_color : lose_color;

    current_y += int(m_distance_between_meta_rows);
    
    GUIEngine::getFont()->draw(text_string, core::recti(x, current_y, UserConfigParams::m_width * 0.96f,
                               y + GUIEngine::getFontHeight()), text_color, false, false, nullptr, true);

    current_y += int(m_distance_between_meta_rows);

    irr::gui::ScalableFont *the_font = increase_density ? GUIEngine::getSmallFont() : GUIEngine::getFont();
    const int line_height = m_distance_between_meta_rows * 0.8f * (increase_density ? 0.8f : 1.0f);

    // Display goals
    if (c_data->getMaxPosition(difficulty) != -1)
    {
        int r = c_data->getMaxPosition(difficulty);
        if (c_data->getMinorMode() == RaceManager::MINOR_MODE_FOLLOW_LEADER)
            r --;

        text_string = _("Required Rank: %i", r);
        text_color = position_passed ? win_color :
                     lower_rank_gp   ? gp_neutral_color : lose_color;
        
        the_font->draw(text_string, core::recti(x, current_y, UserConfigParams::m_width * 0.96f,
                       y + line_height), text_color, false, false, nullptr, true);
        current_y += line_height;
    }
    if (c_data->getTimeRequirement(difficulty) > 0)
    {
        text_string = _("Required Time: %i",
            StringUtils::timeToString(c_data->getTimeRequirement(difficulty)).c_str());
        text_color = time_passed ? win_color : lose_color;
        
        the_font->draw(text_string, core::recti(x, current_y, UserConfigParams::m_width * 0.96f,
                       y + line_height), text_color, false, false, nullptr, true);
        current_y += line_height;
    }
    if (c_data->getEnergy(difficulty) > 0)
    {
        int energy = c_data->getEnergy(difficulty);

        text_string = _("Required Nitro Points: %i", energy);
        text_color = energy_passed ? win_color : lose_color;
        
        the_font->draw(text_string, core::recti(x, current_y, UserConfigParams::m_width * 0.96f,
                       y + line_height), text_color, false, false, nullptr, true);
        current_y += line_height;
    }

    if (c_data->isChallengeFulfilled(true /*best*/) && RaceManager::get()->getDifficulty() != RaceManager::DIFFICULTY_BEST)
    {
        // The translated string might be too long, implement word wrap
        std::vector<irr::gui::GlyphLayout> best_while_slower_layout;
        text_string = _("Reached Requirements of SuperTux");
        the_font->initGlyphLayouts(text_string,
                                   best_while_slower_layout);
        irr::gui::breakGlyphLayouts(best_while_slower_layout,
                                    UserConfigParams::m_width * 0.93f - x,
                                    the_font->getInverseShaping(),
                                    the_font->getScale());
        irr::core::dimension2du dim =
            irr::gui::getGlyphLayoutsDimension(best_while_slower_layout,
                                               line_height,
                                               the_font->getInverseShaping(),
                                               the_font->getScale());
        text_color = special_color;
        
        the_font->draw(best_while_slower_layout, core::recti(x, current_y, x + dim.Width,
                       current_y + dim.Height), text_color, false, false, nullptr);
        current_y += line_height;
    }

    return current_y;
} // displayChallengeInfo

// ----------------------------------------------------------------------------
void RaceResultGUI::displayScreenShots()
{
    const std::vector<std::string> tracks  = RaceManager::get()->getGrandPrix().getTrackNames();
    const std::vector<uint8_t>     reverse = RaceManager::get()->getGrandPrix().getReverse();

    int currentTrack = RaceManager::get()->getTrackNumber();

    int n_sshot = 1;
    for (int i = m_start_track; i < m_end_track; i++)
    {
        Track* track = track_manager->getTrack(tracks[i]);
        GUIEngine::IconButtonWidget* sshot = getWidget<GUIEngine::IconButtonWidget>(
            ("sshot_" + StringUtils::toString(n_sshot)).c_str());
        GUIEngine::LabelWidget* label = getWidget<GUIEngine::LabelWidget>(
            ("sshot_label_" + StringUtils::toString(n_sshot)).c_str());
        assert(sshot != NULL && label != NULL);

        // Network grand prix chooses each track 1 by 1
        if (track == NULL)
        {
            sshot->setImage(file_manager->getAsset(FileManager::GUI_ICON,
                "main_help.png"));
        }
        else
            sshot->setImage(track->getScreenshotFile());

        if (i <= currentTrack)
            sshot->setBadge(GUIEngine::OK_BADGE); // Add completed race badge
        else
            sshot->unsetBadge(GUIEngine::OK_BADGE);

        if (reverse[i])
            sshot->setBadge(GUIEngine::REVERSE_BADGE); // Add reverse direction race badge 
        else
            sshot->unsetBadge(GUIEngine::REVERSE_BADGE);

        label->setText(StringUtils::toWString(i + 1), true);

        n_sshot++;
    }
} // displayScreenShots

//-----------------------------------------------------------------------------
void RaceResultGUI::displayBenchmarkSummary()
{
    assert(RaceManager::get()->isBenchmarking());

    // Draw the title
    static video::SColor white_color = video::SColor(255, 255, 255, 255);
    gui::IGUIFont* font = GUIEngine::getTitleFont();
    int current_x = UserConfigParams::m_width / 2;
    RowInfo *ri = &(m_all_row_infos[0]);
    int current_y = (int)ri->m_y_pos;

    core::stringw title_text = _("Performance Test Results");

    core::rect<s32> pos(current_x, current_y, current_x, current_y);
    font->draw(title_text.c_str(), pos, white_color, true, true);

    // Draw the results
    core::dimension2du rect = font->getDimension(title_text.c_str());
    current_y += rect.Height;
    int info_y = current_y;
    current_x /= 2;
    font = GUIEngine::getFont();
    rect = font->getDimension(title_text.c_str());

    core::stringw info_text[12];
    core::stringw value = StringUtils::toWString(
        StringUtils::timeToString(float(profiler.getTotalFrametime())/1000000.0f, 2, true));
    info_text[0] = _("Test duration: %s",         value);
    value = StringUtils::toWString(profiler.getTotalFrames());
    info_text[1] = _("Number of frames: %s",      value);
    value = StringUtils::toWString(UserConfigParams::m_real_width);
    info_text[2] = _("Horizontal resolution: %s", value);
    value = StringUtils::toWString(UserConfigParams::m_real_height);
    info_text[3] = _("Vertical resolution: %s",   value);
    value = StringUtils::toWString(profiler.getFPSMetricsLow());
    info_text[4] = _("Steady FPS: %s",            value);
    value = StringUtils::toWString(profiler.getFPSMetricsMid());
    info_text[5] = _("Mostly Steady FPS: %s",     value); // TODO - better name
    value = StringUtils::toWString(profiler.getFPSMetricsHigh());
    info_text[6] = _("Typical FPS: %s",           value);

    for (int i=0; i<7; i++)
    {
        pos = core::rect<s32>(current_x, current_y, current_x, current_y);
        font->draw(info_text[i].c_str(), pos, white_color, true, false);
        current_y += (5 * rect.Height) / 4;
    }

    // Draw info on the graphical settings
    current_y = info_y;
    current_x *= 3;

    // Depending on the active renderer, some graphics parameters may be set
    // but inactive. Only the modern GL renderer has direct correspondance
    // between active parameters and what is actually used.
    // We therefore need to check both the parameter value and the current renderer.
    bool vk = (std::string(UserConfigParams::m_render_driver) == "vulkan");
    bool gl = (std::string(UserConfigParams::m_render_driver) == "opengl");
    bool modern_gl = gl && !UserConfigParams::m_force_legacy_device;
    bool directx = (std::string(UserConfigParams::m_render_driver) == "directx9");

    value = StringUtils::toWString((UserConfigParams::m_dynamic_lights && (modern_gl || vk)) ?
                          UserConfigParams::m_scale_rtts_factor * 100 : 100);
    info_text[0] = _("Render resolution: %s%%", value);
    info_text[1] = (UserConfigParams::m_dynamic_lights && (modern_gl || vk)) ? _("Dynamic lights: Enabled") :
                                                                               _("Dynamic lights: Disabled");
    info_text[2] = (!UserConfigParams::m_degraded_IBL && (modern_gl || vk)) ? _("Image-based lighting: Enabled") :
                                                                              _("Image-based lighting: Disabled");
    info_text[3] = (UserConfigParams::m_mlaa && modern_gl) ? _("Anti-aliasing: Enabled") :
                                                             _("Anti-aliasing: Disabled");
    int geometry_detail = UserConfigParams::m_geometry_level;
    info_text[4] = _("Geometry detail: %s",
        geometry_detail == 0 ? _C("Geometry level", "Very low")  :
        geometry_detail == 1 ? _C("Geometry level", "Low")       :
        geometry_detail == 2 ? _C("Geometry level", "Medium")    :
        geometry_detail == 3 ? _C("Geometry level", "High")      :
        geometry_detail == 4 ? _C("Geometry level", "Very high") :
                               _C("Geometry level", "Ultra high"));
    info_text[5] = (UserConfigParams::m_light_shaft && modern_gl) ? _("Light shaft (God rays): Enabled") :
                                                                    _("Light shaft (God rays): Disabled");
    info_text[6] = (UserConfigParams::m_ssao && modern_gl) ?  _("Ambient occlusion: Enabled") :
                                                              _("Ambient occlusion: Disabled");
    value = StringUtils::toWString(UserConfigParams::m_shadows_resolution);
    value = modern_gl ? value : StringUtils::toWString("0");
    info_text[7] = _("Shadow resolution: %s", value);
    bool has_pcss = (UserConfigParams::m_shadows_resolution > 0 && UserConfigParams::m_pcss && modern_gl);
    info_text[8] = has_pcss ? _("Soft shadows: Enabled") :
                              _("Soft shadows: Disabled");
    info_text[9] = UserConfigParams::m_dof ? _("Depth of field: Enabled") :
                                              _("Depth of field: Disabled");
    info_text[10] = UserConfigParams::m_speed_streaks ? _("Speed streaks: Enabled") :
                                                        _("Speed streaks: Disabled");
    value = vk        ? StringUtils::toWString("Vulkan")    :
            modern_gl ? _("OpenGL (modern)")                :
            gl        ? _("OpenGL (legacy)")                :
            directx   ? StringUtils::toWString("DirectX 9") : _("Unknown");
    info_text[11] = value;

    for (int i = 0; i < 12; i++)
    {
        pos = core::rect<s32>(current_x, current_y, current_x, current_y);
        font->draw(info_text[i].c_str(), pos, white_color, true, false);
        current_y += (5 * rect.Height) / 4;
    }
} // displayBenchmarkSummary

// ----------------------------------------------------------------------------
int RaceResultGUI::getFontHeight() const
{
    assert(m_font != NULL);
    return m_font->getDimension(L"A").Height; //Could be any capital letter
} // getFontHeight

// ----------------------------------------------------------------------------
void RaceResultGUI::onResize()
{
    Screen::onResize();
    if (!m_gp_progress_widgets.empty())
        enableGPProgress();
} // onResize

#endif // ifndef SERVER_ONLY
