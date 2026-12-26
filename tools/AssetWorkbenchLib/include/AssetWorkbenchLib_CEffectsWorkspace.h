/*
 *  AssetWorkbenchLib: the Effects mode of the workbench: effect definitions on the stage, on nothing or on a character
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

#ifndef ASSETWORKBENCHLIB_CEFFECTSWORKSPACE_H
#define ASSETWORKBENCHLIB_CEFFECTSWORKSPACE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_GUI_CWORKSPACE_H
#include "gucefGUI_CWorkspace.h"
#define GUCEF_GUI_CWORKSPACE_H
#endif /* GUCEF_GUI_CWORKSPACE_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

class CWorkbenchShell;
class CEffectLayerForm;
class CSocketEditorForm;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The Effects mode: the effect definitions (.gupvfx) of the mounted packs on the shared stage, played by the effect preview
 *  of the shell (CWorkbenchShell::GetEffectPreview()).
 *
 *  Left: the effects (a click selects and plays one; Reload reads the files again) and the host: none (the effect plays on
 *  the ground at the stage origin), the model that is shown, or a model of the mounted packs (opened as the shown asset,
 *  the way the Animator borrows the model view). Centre: a tool bar (Play/Stop, Restart, stacks, radius), the 3D view, the
 *  statistics of the player and the time line (the effect's own clip, or the clip of the character). Right: the tabs
 *  Layers and Sockets, whose panels (GetLayerPanel(), GetSocketPanel()) host the editors of the selected definition and of
 *  the sockets of the character.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CEffectsWorkspace : public GUI::CWorkspace
{
    public:

    static const CORE::CString WorkspaceId;         /**< "effects" */
    static const CORE::CString ToggleSet;           /**< the tool bar of the 3D view while the mode is shown */
    static const CORE::CString ActionPlay;          /**< "effects.play": play or stop the selected effect */
    static const CORE::CString ActionRestart;       /**< "effects.restart": play it from its start */
    static const CORE::CString ActionReload;        /**< "effects.reload": read the effect files of the mounts again */
    static const CORE::CString ActionStacksUp;      /**< "effects.stacksup" */
    static const CORE::CString ActionStacksDown;    /**< "effects.stacksdown" */
    static const CORE::CString ActionRadiusUp;      /**< "effects.radiusup" */
    static const CORE::CString ActionRadiusDown;    /**< "effects.radiusdown" */
    static const CORE::CString ActionParameter;     /**< "effects.parameter": the next game parameter of the selected effect */
    static const CORE::CString ActionValueUp;       /**< "effects.valueup": the parameter up (a float by ParameterStep, an int by 1, a bool on) */
    static const CORE::CString ActionValueDown;     /**< "effects.valuedown": the parameter down (a bool off) */
    static const CORE::CString ActionQuality;       /**< "effects.quality": the next quality level of the audio, 0 after MaxQualityLevel */
    static const Float32 ParameterStep;             /**< 0.1 */
    static const UInt32 MaxQualityLevel = 3;

    /** The first entries of the host list; the models of the mounts follow them */
    enum EHostEntry
    {
        HOSTENTRY_NONE = 0  ,   /**< on the ground at the stage origin */
        HOSTENTRY_SHOWN     ,   /**< the model that is shown */
        HOSTENTRY_COUNT
    };

    explicit CEffectsWorkspace( CWorkbenchShell& shell );

    virtual ~CEffectsWorkspace() GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetTooltip( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Build( GUI::CGUIContext& context, GUI::CWidget& root ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void GetDefaultLayout( UInt32 width, UInt32 height, GUI::CLayoutState& layout ) const GUCEF_VIRTUAL_OVERRIDE;

    /** 'argument': the VFS path of an effect file to select (CWorkbenchShell::OpenEffect()) */
    virtual void OnEnter( const CORE::CString& previousId, const CORE::CString& argument ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnLeave( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool HandleAction( const CORE::CString& actionId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    bool IsActive( void ) const;

    /** Every pulse of the application: the statistics, the buttons, the time line of the effect */
    void Update( void );

    /** An effect was opened (read and selected in the effect preview) while the mode is shown */
    void OnEffectOpened( const CORE::CString& effectId );

    /** Reads the effect files of the mounts into the library of the preview and lists the effects; the number read */
    UInt32 ReloadEffects( void );

    /** Lists the models of the mounts as hosts */
    void RefreshHosts( void );

    /** Selects an effect of the library by id: it plays on the host; false for an unknown id */
    bool SelectEffect( const CORE::CString& effectId );

    /** Chooses a host entry (EHostEntry, or HOSTENTRY_COUNT + the index of a model of GetHostModels()) */
    bool SelectHost( UInt32 entry );

    /** The ids the effect list shows, in its order */
    const CORE::CString::StringVector& GetListedEffects( void ) const;

    /** The VFS paths of the models the host list shows after its first entries */
    const CORE::CString::StringVector& GetHostModels( void ) const;

    /** The panel of the tab Layers: the host of the layer list and the property inspector of the selected definition */
    GUI::CWidget* GetLayerPanel( void ) const;

    /** The panel of the tab Sockets: the host of the socket editor of the character */
    GUI::CWidget* GetSocketPanel( void ) const;

    /** The label with the statistics of the effect player */
    GUI::CWidget* GetStatsLabel( void ) const;

    /** The editor of the layers of the selected effect, in the layer panel; NULL before Build() */
    CEffectLayerForm* GetLayerForm( void ) const;

    /** The editor of the sockets of the character, in the socket panel; NULL before Build() */
    CSocketEditorForm* GetSocketForm( void ) const;

    private:

    CEffectsWorkspace( void );
    CEffectsWorkspace( const CEffectsWorkspace& src );
    CEffectsWorkspace& operator=( const CEffectsWorkspace& src );

    typedef CORE::CTEventHandlerFunctor< CEffectsWorkspace > TEventCallback;

    struct SButton
    {
        CORE::CString actionId;
        GUI::CWidget* widget;
    };
    typedef GUCEF::vector< SButton > TButtonVector;

    class SBorrowed
    {
        public:

        GUI::CWidget* widget;
        GUI::CWidget* home;
        bool wasVisible;
        CORE::CString position;
        CORE::CString size;
    
        SBorrowed( void ) : widget( GUCEF_NULL ), home( GUCEF_NULL ), wasVisible( false ), position(), size() {}
    };
    typedef GUCEF::vector< SBorrowed > TBorrowedVector;

    GUI::CWidget* AddButton( GUI::CGUIContext& context, GUI::CWidget* parent, const CORE::CString& actionId, const CORE::CString& text,
                             const CORE::CString& tooltip, const CORE::CString& position, const CORE::CString& size );
    void Borrow( GUI::CWidget* widget, GUI::CWidget* host );
    void GiveBack( void );
    void ShowEffects( void );
    void ShowHosts( void );
    void UpdateButtons( void );
    void FrameStage( void );

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnEffectClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnHostClicked( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    void OnEffectListChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CWorkbenchShell& m_shell;
    GUI::CGUIContext* m_context;
    GUI::CWidget* m_effectList;
    GUI::CWidget* m_hostList;
    GUI::CWidget* m_toolbar;
    GUI::CWidget* m_viewHost;
    GUI::CWidget* m_timelineHost;
    GUI::CWidget* m_stats;
    GUI::CWidget* m_status;
    UInt32 m_parameterIndex;                    /**< the parameter the value buttons change */
    GUI::CWidget* m_tabs;
    GUI::CWidget* m_layerPanel;
    GUI::CWidget* m_socketPanel;
    CEffectLayerForm* m_layerForm;
    CSocketEditorForm* m_socketForm;
    TButtonVector m_buttons;
    TBorrowedVector m_borrowed;
    CORE::CString::StringVector m_listedEffects;
    CORE::CString::StringVector m_hostModels;
    CORE::CString m_shownStats;
    UInt32 m_hostEntry;
    bool m_effectsRead;
    bool m_hostsRead;
    bool m_active;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CEFFECTSWORKSPACE_H ? */
