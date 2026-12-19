/*
 *  AssetWorkbenchLib: the target windows that are open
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

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOWSET_H
#define ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOWSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOW_H
#include "AssetWorkbenchLib_CWorkbenchTargetWindow.h"
#define ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOW_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOW_H ? */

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
 *  The target windows of a workbench ("Show in target"): makes them, closes them and takes up what their tool bars and close buttons
 *  asked for. Several windows of either target can be open, each with its own stage. The windows of a cook target are closed when its
 *  backend unregisters (the event of the registry comes while the backend can still be found, so the stages go back to it).
 *
 *  Update() belongs to the pulse of the application: it makes the switches of the target that the tool bars asked for and closes the
 *  windows whose close button was used, outside of the events that asked.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CWorkbenchTargetWindowSet : public CORE::CObserver
{
    public:

    typedef CORE::CTEventHandlerFunctor< CWorkbenchTargetWindowSet > TEventCallback;

    static const UInt32 DefaultWidth = 960;
    static const UInt32 DefaultHeight = 600;

    /** The registry and the mounter outlive the set */
    CWorkbenchTargetWindowSet( CWorkbenchStageBackendRegistry& registry, CAssetMounter& mounter );

    virtual ~CWorkbenchTargetWindowSet() GUCEF_VIRTUAL_OVERRIDE;

    /** What the windows that are made from now on are made with, see CWorkbenchTargetWindow */
    void SetWindowSettings( const GUI::CVideoSettings& settings, bool offscreen );

    /** The settings of the windows as given to SetWindowSettings() */
    const GUI::CVideoSettings& GetWindowSettings( void ) const;

    /** Whether the windows are made on the offscreen surface of their line */
    bool IsOffscreen( void ) const;

    void SetInputEnabled( bool enabled );

    void SetPreferCookedFlag( const bool* preferCooked );

    /** The camera of the main window that the windows with the camera link on follow; also given to the windows that are open */
    void SetCameraSource( COrbitController* source );

    /** Makes a window on the line of the cook target, showing the asset when a path is given ("show in target"); NULL with the reason in 'problem' when the window cannot be made. An asset that cannot be shown leaves the window open and is told in 'problem' */
    CWorkbenchTargetWindow* Show( const CORE::CString& cookTarget, const CORE::CString& vfsPath, CORE::CString& problem );

    /** Closes the window and forgets it; false for a window that is not of this set */
    bool Close( CWorkbenchTargetWindow* window );

    void CloseAll( void );

    /** Closes the windows of a cook target; the number of windows that were closed */
    UInt32 CloseTarget( const CORE::CString& cookTarget );

    UInt32 GetCount( void ) const;

    CWorkbenchTargetWindow* GetWindow( UInt32 index ) const;

    /** The number of windows that are made on the line of the cook target */
    UInt32 GetCountForTarget( const CORE::CString& cookTarget ) const;

    /** Applies the switches the tool bars asked for and closes the windows whose close button was used; the number of changes */
    UInt32 Update( void );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::vector< CWorkbenchTargetWindow* > TWindowVector;

    void OnBackendUnregistering( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    CWorkbenchTargetWindowSet( void );
    CWorkbenchTargetWindowSet( const CWorkbenchTargetWindowSet& src );
    CWorkbenchTargetWindowSet& operator=( const CWorkbenchTargetWindowSet& src );

    private:

    CWorkbenchStageBackendRegistry& m_registry;
    CAssetMounter& m_mounter;
    GUI::CVideoSettings m_windowSettings;
    bool m_offscreen;
    bool m_inputEnabled;
    const bool* m_preferCooked;
    COrbitController* m_cameraSource;
    TWindowVector m_windows;
    UInt32 m_nextNumber;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CWORKBENCHTARGETWINDOWSET_H ? */
