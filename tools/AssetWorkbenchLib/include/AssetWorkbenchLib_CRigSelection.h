/*
 *  AssetWorkbenchLib: the joints of a rig that are selected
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

#ifndef ASSETWORKBENCHLIB_CRIGSELECTION_H
#define ASSETWORKBENCHLIB_CRIGSELECTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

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
 *  The joints of a rig that are selected, by name (the indices of joints change when joints are added or removed). The bone
 *  tree, the viewport, the inspector and the tools share one selection: each changes it and follows SelectionChangedEvent.
 *  The order is the order of selection; the last one is the primary joint (the one the inspector describes). A change that
 *  leaves the selection as it was notifies nothing.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CRigSelection : public CORE::CNotifier
{
    public:

    static const CORE::CEvent SelectionChangedEvent;
    static void RegisterEvents( void );

    /** How a click combines with what is selected: Shift adds, Ctrl toggles, without either the joint is all that is selected */
    enum ECombine
    {
        COMBINE_REPLACE = 0 ,
        COMBINE_ADD         ,
        COMBINE_TOGGLE
    };

    CRigSelection( void );

    virtual ~CRigSelection();

    /** Only this joint is selected; an empty name clears the selection */
    void Select( const CORE::CString& jointName );

    /** Selects these joints only, in this order */
    void SelectAll( const CORE::CString::StringVector& jointNames );

    /** Adds a joint (it becomes the primary one) */
    void Add( const CORE::CString& jointName );

    /** Adds a joint that is not selected, removes one that is */
    void Toggle( const CORE::CString& jointName );

    void Remove( const CORE::CString& jointName );

    void Clear( void );

    /** Applies a pick: replace, add or toggle; a pick of nothing (an empty name) clears the selection when replacing and does nothing otherwise */
    void Apply( const CORE::CString& jointName, ECombine combine );

    /** The way to combine of a click with these modifiers (INPUT::KEYMOD_*) */
    static ECombine GetCombineForModifiers( UInt32 modifiers );

    bool IsSelected( const CORE::CString& jointName ) const;

    bool IsEmpty( void ) const;

    UInt32 GetCount( void ) const;

    const CORE::CString::StringVector& GetSelected( void ) const;

    /** The joint selected last, empty when nothing is selected */
    CORE::CString GetPrimary( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    void SetSelected( const CORE::CString::StringVector& names );

    CRigSelection( const CRigSelection& src );
    CRigSelection& operator=( const CRigSelection& src );

    private:

    CORE::CString::StringVector m_selected;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CRIGSELECTION_H ? */
