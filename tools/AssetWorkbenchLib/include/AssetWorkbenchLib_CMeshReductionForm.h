/*
 *  AssetWorkbenchLib: the form that reduces the triangles of a model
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

#ifndef ASSETWORKBENCHLIB_CMESHREDUCTIONFORM_H
#define ASSETWORKBENCHLIB_CMESHREDUCTIONFORM_H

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
 *  What the user gives CWorkbenchReduction: how many triangles stay (a number, a part or a percentage), how far the surface may move and
 *  what happens to the cards of foliage, what the textures of the reduced model become, with the buttons that reduce, switch between the original
 *  and the reduced model, save a copy, keep the reduction for the asset and inspect the surface. The form does nothing itself: a button is an ActionRequestedEvent.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CMeshReductionForm : public GUI::CFormEx
{
    public:

    static const CORE::CEvent ActionRequestedEvent;     /**< TCloneableString, the name of the button: one of the texts below */
    static void RegisterEvents( void );

    static const CORE::CString ActionReduce;            /**< "Reduce" */
    static const CORE::CString ActionToggle;            /**< "Toggle": the original or the reduced model */
    static const CORE::CString ActionSave;              /**< "Save" */
    static const CORE::CString ActionKeep;              /**< "Keep" */
    static const CORE::CString ActionInspect;           /**< "Inspect": the inspection of the surface */
    static const CORE::CString ActionClose;             /**< "Close" */

    CMeshReductionForm( void );
    explicit CMeshReductionForm( GUI::CIGUIContext* context );
    virtual ~CMeshReductionForm() GUCEF_VIRTUAL_OVERRIDE;

    /** Makes the form in the place of 'placeholder', which it fills */
    bool Build( GUI::CWidget* placeholder );

    /** What the fields say; the foliage as "auto", "on" or "off" */
    CORE::CString GetTarget( void ) const;
    CORE::CString GetDeviation( void ) const;
    CORE::CString GetFoliage( void ) const;
    void SetFields( const CORE::CString& target, const CORE::CString& deviation, const CORE::CString& foliage );

    /** What the fields of the textures say: the method by its name in the settings ("auto", "keep", "rebake", "newLayout", "leave"), the side
     *  of the textures in texels and the side of a pixel at the nearest view in metres; empty for what follows from the model */
    CORE::CString GetTextureMethod( void ) const;
    CORE::CString GetTextureSize( void ) const;
    CORE::CString GetPixelSize( void ) const;
    void SetTextureFields( const CORE::CString& method, const CORE::CString& textureSize, const CORE::CString& pixelSize );

    /** What can be done now: a reduction, and with 'hasResult' what needs one; 'canKeep' for an asset of a store */
    void SetState( bool canReduce, bool hasResult, bool showsReduced, bool canKeep );

    void SetStatus( const CORE::CString& status );
    CORE::CString GetStatus( void ) const;

    /** Presses a button as a click does (tests, scripts); false for a disabled one */
    bool Press( const CORE::CString& action );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnPostLayoutLoad( void ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CMeshReductionForm > TEventCallback;

    void OnButtonActivated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );
    CORE::CString GetText( const char* widget ) const;
    void SetButtonEnabled( const CORE::CString& name, bool enabled );

    CMeshReductionForm( const CMeshReductionForm& src );
    CMeshReductionForm& operator=( const CMeshReductionForm& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CMESHREDUCTIONFORM_H ? */
