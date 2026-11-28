/*
 *  Launcher: product launcher and updater
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef LAUNCHER_CLAUNCHERSETTINGSPAGEFORM_H
#define LAUNCHER_CLAUNCHERSETTINGSPAGEFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CSETTINGSPAGEFORM_H
#include "gucefGUI_CSettingsPageForm.h"
#define GUCEF_GUI_CSETTINGSPAGEFORM_H
#endif /* GUCEF_GUI_CSETTINGSPAGEFORM_H ? */

#ifndef LAUNCHER_CLAUNCHERSETTINGS_H
#include "Launcher_CLauncherSettings.h"
#define LAUNCHER_CLAUNCHERSETTINGS_H
#endif /* LAUNCHER_CLAUNCHERSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace LAUNCHER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The page "Launcher" of the settings window (GUI::CSettingsForm): the language, whether the launcher closes after a product
 *  started, reduced motion, data saving, the text size, the rotation of the news and what a new install does about
 *  updates. It edits the Launcher section of a CLauncherSettings: ApplySettings() takes the values of the widgets into it and
 *  notifies the SettingsAppliedEvent of the page base class; the application applies what changed (the language at once, the rest when the
 *  shell is made again). There is no start with the OS setting: that needs a block of gucefCORE that does not exist.
 *
 *  The settings are not owned and have to outlive the page. For the thread of the GUI.
 */
class CLauncherSettingsPageForm : public GUI::CSettingsPageForm
{
    public:

    CLauncherSettingsPageForm( void );

    explicit CLauncherSettingsPageForm( CLauncherSettings* settings );

    virtual ~CLauncherSettingsPageForm() GUCEF_VIRTUAL_OVERRIDE;

    void SetLauncherSettings( CLauncherSettings* settings );

    CLauncherSettings* GetLauncherSettings( void ) const;

    /** The languages the table of texts has; the list of the page is made of them (the current one is always in it) */
    CORE::CString::StringVector GetLanguageChoices( void ) const;

    /** The values of the widgets as settings, nothing is applied */
    CLauncherSettings GetSettingsFromWidgets( void );

    virtual CORE::CString GetTitle( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void ReadSettings( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ApplySettings( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void BuildLayout( CORE::CDataNode& layout ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CLauncherSettingsPageForm( const CLauncherSettingsPageForm& src );                  /**< not implemented */
    CLauncherSettingsPageForm& operator=( const CLauncherSettingsPageForm& src );       /**< not implemented */

    CLauncherSettings* m_settings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace LAUNCHER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* LAUNCHER_CLAUNCHERSETTINGSPAGEFORM_H ? */
