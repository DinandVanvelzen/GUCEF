/*
 *  AssetWorkbenchLib: the controls of the surface inspection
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

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONFORM_H
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONFORM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CFORMEX_H
#include "gucefGUI_CFormEx.h"
#define GUCEF_GUI_CFORMEX_H
#endif /* GUCEF_GUI_CFORMEX_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H
#include "AssetWorkbenchLib_CModelPartImportance.h"
#define ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H
#endif /* ASSETWORKBENCHLIB_CMODELPARTIMPORTANCE_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACEINSPECTIONVIEW_H
#include "AssetWorkbenchLib_CSurfaceInspectionView.h"
#define ASSETWORKBENCHLIB_CSURFACEINSPECTIONVIEW_H
#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CSURFACEPAINTER_H
#include "AssetWorkbenchLib_CSurfacePainter.h"
#define ASSETWORKBENCHLIB_CSURFACEPAINTER_H
#endif /* ASSETWORKBENCHLIB_CSURFACEPAINTER_H ? */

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The controls over the 3D view for CWorkbenchSurfaceInspection: which view of the surface, of which model, from which place, and the parts of the
 *  model with their importance. The scale of the view and what was found are shown below them. The form holds no state of its own: it asks
 *  with ActionRequestedEvent, and its owner sets what it shows.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CSurfaceInspectionForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent ActionRequestedEvent;     /**< TCloneableString: one of the actions */

    static const CORE::CString ActionView;              /**< another view was chosen: GetView() */
    static const CORE::CString ActionShown;             /**< another model was chosen: GetShown() */
    static const CORE::CString ActionCamera;            /**< another distance or elevation was chosen: GetDistance(), GetElevation() */
    static const CORE::CString ActionTurn;              /**< to the next direction around the model */
    static const CORE::CString ActionPart;              /**< another part was chosen: GetPart() */
    static const CORE::CString ActionSetPart;           /**< the part gets the importance GetImportance() */
    static const CORE::CString ActionRemovePart;        /**< the part has the importance of what it is in again */
    static const CORE::CString ActionSheet;             /**< the contact sheet of the comparison */
    static const CORE::CString ActionClose;

    static void RegisterEvents( void );

    explicit CSurfaceInspectionForm( GUI::CIGUIContext* context );
    virtual ~CSurfaceInspectionForm() GUCEF_VIRTUAL_OVERRIDE;

    /** 'distances' and 'elevations' are the choices for the camera, in metres and degrees */
    bool Build( GUI::CWidget* placeholder, const GUCEF::vector< Float32 >& distances, const GUCEF::vector< Float32 >& elevations );

    CSurfacePainter::EView GetView( void ) const;
    CSurfaceInspectionView::EShown GetShown( void ) const;

    /** The index of the distance; -1 for a camera that is moved by hand */
    Int32 GetDistance( void ) const;
    UInt32 GetElevation( void ) const;

    /** The index of the part in the list of SetParts(); -1 for none */
    Int32 GetPart( void ) const;
    CORE::CString GetImportance( void ) const;
    void SetImportance( const CORE::CString& text );

    void SetTitle( const CORE::CString& title );
    void SetView( CSurfacePainter::EView view );
    void SetShown( CSurfaceInspectionView::EShown shown );
    void SetCamera( Int32 distance, UInt32 elevation );

    /** The parts to choose from, with their importance; 'picked' is the index of the chosen one, -1 for none */
    void SetParts( const CModelPartImportance::TPartVector& parts, Int32 picked );

    /** Which buttons can be used: whether the importance can be changed, whether the chosen part has a value of its own, and whether there is a contact sheet */
    void SetState( bool canSetParts, bool isPartNamed, bool hasSheet );

    /** The texts below the five colours of the scale; an empty list hides the scale */
    void SetScale( CSurfacePainter::EView view, const CORE::CString::StringVector& texts );

    void SetStatus( const CORE::CString& status );
    CORE::CString GetStatus( void ) const;

    /** Does what the user does with a control; false for a button that cannot be used now */
    bool Press( const CORE::CString& action );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CSurfaceInspectionForm > TEventCallback;

    CSurfaceInspectionForm( const CSurfaceInspectionForm& src );              /**< not implemented */
    CSurfaceInspectionForm& operator=( const CSurfaceInspectionForm& src );   /**< not implemented */

    void OnControlUsed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    Int32 GetChoice( const char* widget ) const;
    void SetChoice( const char* widget, Int32 index );
    void SetWidgetText( const CORE::CString& widget, const CORE::CString& text );
    void SetWidgetEnabled( const CORE::CString& widget, bool enabled );

    CORE::CString m_distances;
    CORE::CString m_elevations;
    CORE::CString m_parts;
    bool m_isUpdating;      /**< the owner sets a value: it is not told about it */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CSURFACEINSPECTIONFORM_H ? */
