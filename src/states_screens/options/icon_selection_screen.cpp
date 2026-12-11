//  SuperTuxKart - a fun racing game with go-kart
//  Copyright (C) 2018 SuperTuxKart-Team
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

#include "states_screens/options/icon_selection_screen.hpp"

#include "config/player_manager.hpp"
#include "guiengine/widget.hpp"
#include "guiengine/widgets/dynamic_ribbon_widget.hpp"
#include "karts/kart_properties.hpp"
#include "karts/kart_properties_manager.hpp"
#include "states_screens/dialogs/icon_path_input_dialog.hpp"
#include "states_screens/state_manager.hpp"

using namespace GUIEngine;

// ----------------------------------------------------------------------------
IconSelectionScreen::IconSelectionScreen() : Screen("icon_selection.stkgui")
{
    m_player_profile = NULL;
}   // IconSelectionScreen

// ----------------------------------------------------------------------------
IconSelectionScreen::~IconSelectionScreen()
{}   // ~IconSelectionScreen

// ----------------------------------------------------------------------------
void IconSelectionScreen::loadedFromFile()
{

    m_buttons_widget = getWidget<RibbonWidget>("buttons");
    assert(m_buttons_widget);

    m_kart_icons_widget = getWidget<DynamicRibbonWidget>("kart_icons");
    assert(m_kart_icons_widget);

    m_kart_icons_widget->updateItemDisplay();
}   // loadedFromFile

// ----------------------------------------------------------------------------
void IconSelectionScreen::beforeAddingWidget()
{

    m_kart_icons_widget = getWidget<DynamicRibbonWidget>("kart_icons");
    assert(m_kart_icons_widget);

    m_kart_icons_widget->clearItems();
    for(unsigned int i=0; i<kart_properties_manager->getNumberOfKarts(); i++)
    {
        const KartProperties* kp = kart_properties_manager->getKartById(i);
        if (!kp) continue;

        m_kart_icons_widget->addItem(
            kp->getName(),
            kp->getIdent(),
            kp->getAbsoluteIconFile(),
            0,
            IconButtonWidget::ICON_PATH_TYPE_ABSOLUTE
        );

    }

    // Icon Upload not supported in mobile
#ifdef MOBILE_STK
    m_buttons_widget = getWidget<RibbonWidget>("buttons");
    assert(m_buttons_widget);

    int upload_button_index = m_buttons_widget->findItemNamed("upload");
    if (upload_button_index != -1)
    {
        GUIEngine::Widget* upload_button = &m_buttons_widget->getChildren()[upload_button_index];
        upload_button->setVisible(false);
    }
#endif

}   // beforeAddingWidget

// ----------------------------------------------------------------------------
void IconSelectionScreen::init()
{
    Screen::init();
    m_kart_icons_widget->updateItemDisplay();
}   // init

// ----------------------------------------------------------------------------
void IconSelectionScreen::tearDown()
{
    m_selected_kart.clear();
    Screen::tearDown();
}   // tearDown

// ----------------------------------------------------------------------------
void IconSelectionScreen::eventCallback(Widget* widget, const std::string& name,
                                        const int playerID)
{
    if (name == "back")
    {
        StateManager::get()->escapePressed();
    }

    if (name == "kart_icons")
    {
        m_selected_kart = m_kart_icons_widget->getSelectionIDString(PLAYER_ID_GAME_MASTER);

        if (!m_selected_kart.empty())
        {
            m_kart_icons_widget->setBadge(m_selected_kart, GUIEngine::OK_BADGE);
            m_kart_icons_widget->updateItemDisplay();
        }
    }

    else if (name == "buttons")
    {
        const std::string& selection = m_buttons_widget->
                                    getSelectionIDString(PLAYER_ID_GAME_MASTER);

        if (selection == "upload")
        {
            new IconPathInputDialog(m_player_profile);
            return;
        }
        else if (selection == "apply")
        {
            if (!m_selected_kart.empty())
            {
                m_player_profile->setIconFromKart(m_selected_kart);
            }

            StateManager::get()->escapePressed();
            return;
        }
    }
    return;

}   // eventCallback

#endif // ifndef SERVER_ONLY
