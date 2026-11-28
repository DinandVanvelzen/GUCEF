/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
 *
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

#ifndef GUCEF_GUI_CINSTALLSETTINGSFORM_H
#define GUCEF_GUI_CINSTALLSETTINGSFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CINSTALLSETTINGS_H
#include "gucefGUI_CInstallSettings.h"
#define GUCEF_GUI_CINSTALLSETTINGS_H
#endif /* GUCEF_GUI_CINSTALLSETTINGS_H ? */

#ifndef GUCEF_GUI_CSETTINGSPAGEFORM_H
#include "gucefGUI_CSettingsPageForm.h"
#define GUCEF_GUI_CSETTINGSPAGEFORM_H
#endif /* GUCEF_GUI_CSETTINGSPAGEFORM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPathFieldForm;

/**
 *  The page "Downloads & installs" of CSettingsForm, registered by CSettingsForm::RegisterStandardPages() as "Install": it
 *  shows a CInstallSettings. Any application that downloads content can add it. Widgets (by name):
 *
 *      InstallLocation     the folder content is installed in: a path field (CPathFieldForm) with a button to browse
 *      DownloadLimit       KiB per second, 0 for no limit
 *      UploadLimit         KiB per second, 0 for no limit; follows AllowSeeding (nothing is uploaded without seeding)
 *      ParallelDownloads   how many downloads run side by side
 *      AutoUpdate          what happens when an update is available: Off, Download only, Download and install
 *      AllowSeeding        whether downloaded content may be shared with others
 *      Sources             the sources in the order they are asked, the first first
 *      SourceUp            moves the source selected in Sources one place up
 *      SourceDown          moves the source selected in Sources one place down
 *
 *  The sources are named by the application (SetAvailableSources()); the page knows nothing of what they are. The list shows
 *  the order of the settings, restricted to the sources that are available, and the available sources the settings do not
 *  mention behind them. Sources of the settings that are not available are kept behind the others when the settings are applied,
 *  so a source that is missing for a while does not lose its place.
 *
 *  Apply takes the values into the settings (GetInstallSettings()) and notifies SettingsAppliedEvent; the application hands the
 *  settings to the part that downloads.
 */
class GUCEF_GUI_PUBLIC_CPP CInstallSettingsForm : public CSettingsPageForm
{
    public:

    typedef GUCEF::vector< CString > TStringVector;

    CInstallSettingsForm( void );

    virtual ~CInstallSettingsForm();

    /** The settings in use; ReadSettings() shows them */
    void SetInstallSettings( const CInstallSettings& settings );

    const CInstallSettings& GetInstallSettings( void ) const;

    /** The names of the sources there are, in the order the application likes them (the order of a source the settings do not mention) */
    void SetAvailableSources( const TStringVector& sourceNames );

    const TStringVector& GetAvailableSources( void ) const;

    /** Puts the sources in the given order, as the settings with that order would show them; applied with Apply like any change of the page */
    void SetSourceOrder( const TStringVector& sourceNames );

    /** The sources in the order the list shows them */
    const TStringVector& GetSourceOrder( void ) const;

    /** Moves a source one place up or down in the list, as the buttons do; false at the end of the list or for an index that is no source */
    bool MoveSourceUp( UInt32 index );

    bool MoveSourceDown( UInt32 index );

    /** The settings as the widgets have them now */
    CInstallSettings GetSettingsFromWidgets( void );

    /** The path field of the install location, once the page is built; an application adds the file systems it can browse with it (CPathFieldForm::AddRoot()) */
    CPathFieldForm* GetInstallLocationField( void ) const;

    virtual CString GetTitle( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void ReadSettings( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool ApplySettings( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void BuildLayout( CORE::CDataNode& layout ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CInstallSettingsForm > TEventCallback;

    void OnSourceUpActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSourceDownActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnSourcesSelectionChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    /** The order of 'preferred' restricted to what is available, the available sources that are not in it behind them */
    TStringVector OrderSources( const TStringVector& preferred ) const;

    bool MoveSource( UInt32 index, Int32 direction );
    void ShowSources( Int32 selectedIndex );
    void UpdateEnabledRows( void );

    CInstallSettingsForm( const CInstallSettingsForm& src );
    CInstallSettingsForm& operator=( const CInstallSettingsForm& src );

    private:

    CInstallSettings m_settings;
    TStringVector m_availableSources;
    TStringVector m_sourceOrder;        /**< what the list shows, in its order */
    CPathFieldForm* m_locationField;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CINSTALLSETTINGSFORM_H ? */
