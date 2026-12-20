/*
 *  AssetWorkbenchLib: the panel of the photobooth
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

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHFORM_H
#define ASSETWORKBENCHLIB_CPHOTOBOOTHFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef GUCEF_GUI_CCOLOURFIELDFORM_H
#include "gucefGUI_CColourFieldForm.h"
#define GUCEF_GUI_CCOLOURFIELDFORM_H
#endif /* GUCEF_GUI_CCOLOURFIELDFORM_H ? */

#ifndef GUCEF_GUI_CLIGHTRIGFORM_H
#include "gucefGUI_CLightRigForm.h"
#define GUCEF_GUI_CLIGHTRIGFORM_H
#endif /* GUCEF_GUI_CLIGHTRIGFORM_H ? */

#ifndef GUCEF_GUI_CPATHFIELDFORM_H
#include "gucefGUI_CPathFieldForm.h"
#define GUCEF_GUI_CPATHFIELDFORM_H
#endif /* GUCEF_GUI_CPATHFIELDFORM_H ? */

#ifndef ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#include "AssetWorkbenchLib_CPhotoboothSettings.h"
#define ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H
#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The panel of the photobooth, top to bottom in the order of the work: the background (colour or picture, transparency), the
 *  model and the camera, the lights (GUI::CLightRigForm), the size, the animation and the output files, each a group that folds; below them,
 *  always in view, the output folder with the button that opens it, the Take picture button with the progress, and what came
 *  of the last photo. It takes the place of a widget of another form (Build( placeholder ) fills that widget).
 *
 *  The form shows and edits settings (SetSettings(), GetSettings()) and tells what the user wants; the application applies it
 *  to its stage, takes the photos and keeps the settings. The lights are edited through GetLightRigForm(), whose events the
 *  application follows itself. SetSettings() and the other setters notify nothing.
 *
 *  Events: SettingsChangedEvent (TCloneableUInt32 of EChange bits), FrameRequestedEvent, TakePictureRequestedEvent,
 *  CancelRequestedEvent (also Escape while a photo is taken), OpenFolderRequestedEvent and ResultActivatedEvent (a click on
 *  the status of a photo).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CPhotoboothForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent SettingsChangedEvent;
    static const CORE::CEvent FrameRequestedEvent;
    static const CORE::CEvent TakePictureRequestedEvent;
    static const CORE::CEvent CancelRequestedEvent;
    static const CORE::CEvent OpenFolderRequestedEvent;
    static const CORE::CEvent ResultActivatedEvent;

    static void RegisterEvents( void );

    /** The text of the button that opens the output folder */
    static const CORE::CString OpenFolderText;      /**< "Open photo output directory" */

    /** What of the settings a change of the user touched */
    enum EChange
    {
        CHANGE_BACKGROUND   = 0x01 ,
        CHANGE_PROJECTION   = 0x02 ,
        CHANGE_FIELDOFVIEW  = 0x04 ,
        CHANGE_ORTHOHEIGHT  = 0x08 ,    /**< GetOrthoHeight() */
        CHANGE_MODEL        = 0x10 ,
        CHANGE_SIZE         = 0x20 ,
        CHANGE_OUTPUT       = 0x40
    };

    enum ESection
    {
        SECTION_BACKGROUND = 0  ,
        SECTION_CAMERA          ,
        SECTION_LIGHTS          ,
        SECTION_SIZE            ,
        SECTION_ANIMATION       ,
        SECTION_OUTPUT          ,
        SECTION_COUNT
    };

    explicit CPhotoboothForm( GUI::CIGUIContext* context );

    virtual ~CPhotoboothForm();

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    void SetSettings( const CPhotoboothSettings& settings );

    const CPhotoboothSettings& GetSettings( void ) const;

    /** The field of view and the height of the orthographic window of the camera of the view, which the camera controls change */
    void SetViewValues( Float32 fieldOfView, Float32 orthoHeight );

    /** The height of the orthographic window as the user set it */
    Float32 GetOrthoHeight( void ) const;

    /** The folder the field shows while the settings name none */
    void SetDefaultOutputFolder( const CORE::CString& folder );

    /** The cook targets besides that of the window that can draw a photo; the choice of the engine shows when there is one */
    void SetCookTargets( const CORE::CString::StringVector& targets );

    /** While a photo is taken the settings cannot be changed, Cancel is offered and the progress (0 to 1) shown */
    void SetBusy( bool busy, Float32 progress );

    bool IsBusy( void ) const;

    /** What the line below Take picture says */
    void SetStatus( const CORE::CString& text );

    const CORE::CString& GetStatus( void ) const;

    void SetSectionExpanded( ESection section, bool expanded );

    bool IsSectionExpanded( ESection section ) const;

    /** "9 render tiles, about 83 MiB while the photo is taken" */
    static CORE::CString DescribeCost( const CPhotoboothSettings& settings );

    GUI::CLightRigForm* GetLightRigForm( void ) const;
    GUI::CColourFieldForm* GetColourField( void ) const;
    GUI::CPathFieldForm* GetImageField( void ) const;
    GUI::CPathFieldForm* GetFolderField( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPreLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CPhotoboothForm > TEventCallback;

    void OnHeaderActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnValueChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnColourChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnEditLeft( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnStatusClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnKeyDown( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnFrameStarted( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    UInt32 ReadWidget( const CORE::CString& name );
    UInt32 ReadSize( const CORE::CString& name );
    UInt32 ReadAnimation( const CORE::CString& name );
    void ShowSettings( void );
    void ShowBackground( void );
    void ShowCamera( void );
    void ShowSize( void );
    void ShowAnimation( void );
    void ShowOutput( void );
    void ShowSections( void );
    CORE::CString CookTargetItems( void ) const;
    void ShowBusy( void );
    void ShowEstimate( const CORE::CString& problem );
    void UpdateMetrics( void );
    void NotifyChange( UInt32 changes );

    void SetText( const char* widget, const CORE::CString& text );
    void SetChecked( const char* widget, bool checked );
    void SetSelected( const char* widget, Int32 index );
    void SetNumber( const char* widget, Float32 value );
    void SetShown( const char* widget, bool shown );
    bool IsChecked( const char* widget );
    Int32 GetSelected( const char* widget );
    Float32 GetNumber( const char* widget );

    CPhotoboothForm( const CPhotoboothForm& src );
    CPhotoboothForm& operator=( const CPhotoboothForm& src );

    private:

    CPhotoboothSettings m_settings;
    GUI::CColourFieldForm* m_colourField;
    GUI::CPathFieldForm* m_imageField;
    GUI::CPathFieldForm* m_folderField;
    GUI::CLightRigForm* m_lightRigForm;
    CORE::CString::StringVector m_cookTargets;     /**< the choices of CookTarget after the first, which is the window */
    CORE::CString m_defaultFolder;
    CORE::CString m_status;
    Float32 m_orthoHeight;
    Float32 m_aspect;               /**< width over height while the aspect is locked */
    Float32 m_progress;
    bool m_expanded[ SECTION_COUNT ];
    bool m_lockAspect;
    bool m_busy;
    bool m_showing;                 /**< the form sets its widgets itself: no change of the user */
    Int32 m_fontLineHeight;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CPHOTOBOOTHFORM_H ? */
