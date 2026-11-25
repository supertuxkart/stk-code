//  SuperTuxKart - a fun racing game with go-kart
//  Copyright (C) 2010-2015 Marianne Gagnon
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

#include "states_screens/dialogs/icon_path_info_dialog.hpp"
#include "states_screens/dialogs/icon_path_input_dialog.hpp"
#include "guiengine/widgets/ribbon_widget.hpp"
#include "guiengine/widgets/label_widget.hpp"
#include "states_screens/state_manager.hpp"
#include "utils/translation.hpp"
#include "utils/string_utils.hpp"

using namespace GUIEngine;

// ----------------------------------------------------------------------------
IconPathInfoDialog::IconPathInfoDialog(PlayerProfile* pp, BaseUserScreen* user_screen)
                     : ModalDialog(0.7f, 0.6f, MODAL_DIALOG_LOCATION_CENTER)
{
    loadFromFile("icon_path_info_dialog.stkgui");

    m_player_profile = pp;
    m_parent_screen = user_screen;

    m_buttons_widget = getWidget<RibbonWidget>("buttons");
    assert(m_buttons_widget);
}   // IconPathInfoDialog

void IconPathInfoDialog::init()
{
    ModalDialog::init();
}

// ----------------------------------------------------------------------------
IconPathInfoDialog::~IconPathInfoDialog()
{}   // ~IconPathInfoDialog

// ----------------------------------------------------------------------------
void IconPathInfoDialog::beforeAddingWidgets()
{
    LabelWidget* label_widget = getWidget<LabelWidget>("info_label");
    assert(label_widget);
    label_widget->setText(_(
        "An icon path is simply the location of an image file on your computer.\n\n"
        "To use your own avatar, follow these steps:\n"
        "    1. Find your image in your file manager (such as Downloads or Pictures).\n"
        "    2. Copy its full file path.\n"
        "    3. Paste the path into the text box and click Validate.\n\n"
        "Tips: \n - Supported formats are .png, .jpg, and .jpeg.\n"
        " - Square images (1:1 ratio) look best!"
    ), false);
}   // beforeAddingWidgets

// ----------------------------------------------------------------------------
GUIEngine::EventPropagation
            IconPathInfoDialog::processEvent(const std::string& eventSource)
{

    if (eventSource == "buttons")
    {

        const std::string& selection = m_buttons_widget->
                                    getSelectionIDString(PLAYER_ID_GAME_MASTER);

        if (selection == "return")
        {
            new IconPathInputDialog(m_player_profile, m_parent_screen);
            return GUIEngine::EVENT_BLOCK;
        }
        else if (selection == "cancel")
        {
            ModalDialog::dismiss();
            return GUIEngine::EVENT_BLOCK;
        }
    }
    return GUIEngine::EVENT_LET;
}   // processEvent
