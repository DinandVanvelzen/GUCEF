/*
 *  assetpluginBLEND: An action of slots, layers and strips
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

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSLOTTEDACTION_H
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSLOTTEDACTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#include "assetpluginBLEND_CBlendStructView.h"
#define GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSTRUCTVIEW_H ? */

#ifndef GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#include "assetpluginBLEND_macros.h"
#define GUCEF_ASSETPLUGIN_BLEND_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_BLEND_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace BLEND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An action of the layered kind (Blender 4.2 experimental, 4.4 and 5.0): the curves are not on the action but in the
 *  channel bags of the keyframe strips of its layers, one channel bag per slot (the experimental 4.2 build calls the
 *  slots bindings). A slot names what the action animates ("OBCube" is the object Cube, "KEShapes" a shape key datablock)
 *  and the animation data of that datablock holds the handle of the slot it uses. An action of the earlier kind has its
 *  curves in a list of its own and no slots.
 */
class GUCEF_ASSETPLUGIN_BLEND_EXPORT_CPP CBlendSlottedAction
{
    public:

    /** A slot: its handle (the number the animation data refers to), its identifier (the ID code and name) */
    class CSlot
    {
        public:

        CSlot( void );
        CSlot( Int64 handle, const CORE::CString& identifier );

        Int64 GetHandle( void ) const;
        const CORE::CString& GetIdentifier( void ) const;

        /** The two letter ID code that the identifier starts with ("OB", "KE", "ME") */
        CORE::CString GetIdCode( void ) const;

        /** The name of the datablock that the identifier names, without the ID code */
        CORE::CString GetIdName( void ) const;

        private:

        Int64 m_handle;
        CORE::CString m_identifier;
    };

    CBlendSlottedAction( const CBlendStructView& action );

    /** Whether the action has layers or slots */
    bool IsSlotted( void ) const;

    UInt32 GetSlotCount( void ) const;
    const CSlot& GetSlot( UInt32 index ) const;

    /** The slot with the handle, NULL when the action has none */
    const CSlot* FindSlot( Int64 handle ) const;

    /** The curves of the slot, from every strip of every layer in the order of the layers */
    void GetFCurves( Int64 slotHandle, CBlendStructView::TViewVector& curves ) const;

    /** The slot that animation data has assigned (the handle), -1 when it names none */
    static Int64 GetAssignedSlot( const CBlendStructView& animationData );

    private:

    CBlendStructView m_action;
    GUCEF::vector< CSlot > m_slots;
    bool m_isSlotted;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                   //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace BLEND */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_BLEND_CBLENDSLOTTEDACTION_H ? */
