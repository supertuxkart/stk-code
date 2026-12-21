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
#ifndef __HEADER_ICON_SELECTION_HPP__
#define __HEADER_ICON_SELECTION_HPP__

#include <string>

#include "guiengine/screen.hpp"
#include "utils/cpp2011.hpp"

class PlayerProfile;

namespace GUIEngine
{
    class Widget;
    class RibbonWidget;
    class DynamicRibbonWidget;
}

/**
 * \brief Screen allowing players to pick an icon for their profile.
 * \ingroup states_screens
 */
class IconSelectionScreen : public GUIEngine::Screen,
                public GUIEngine::ScreenSingleton<IconSelectionScreen>
{
    friend class GUIEngine::ScreenSingleton<IconSelectionScreen>;

private:
    IconSelectionScreen();
    ~IconSelectionScreen();

    /** The player profile being customized. */
    PlayerProfile*  m_player_profile;

    /** The scrollable grid containing all kart icons. */
    GUIEngine::DynamicRibbonWidget* m_kart_icons_widget;

    /** The action buttons bar (Upload / Apply). */
    GUIEngine::RibbonWidget* m_buttons_widget;

    /** Codename of the currently selected kart in the grid. */
    std::string m_selected_kart;

public:
    /** \brief Sets the target player profile whose icon will be modified. */
    void setProfile(PlayerProfile* pp) { m_player_profile = pp; }

    /** \brief implement callback from parent class GUIEngine::Screen */
    virtual void loadedFromFile() OVERRIDE;

    /** \brief implement callback from parent class GUIEngine::Screen */
    virtual void beforeAddingWidget() OVERRIDE;

    /** \brief implement callback from parent class GUIEngine::Screen */
    virtual void init() OVERRIDE;

    /** \brief implement callback from parent class GUIEngine::Screen */
    virtual void tearDown() OVERRIDE;

    /** \brief implement callback from parent class GUIEngine::Screen */
    virtual void eventCallback(GUIEngine::Widget* widget,
                                const std::string& name,
                                const int playerID) OVERRIDE;
};

#endif
#endif // ifndef SERVER_ONLY
