/*
 *  gucefVECTORGFX: the names of the properties that every element can have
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

#ifndef GUCEF_VECTORGFX_CSCENEPROPERTIES_H
#define GUCEF_VECTORGFX_CSCENEPROPERTIES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_VECTORGFX_MACROS_H
#include "gucefVECTORGFX_macros.h"
#define GUCEF_VECTORGFX_MACROS_H
#endif /* GUCEF_VECTORGFX_MACROS_H ? */

#ifndef GUCEF_VECTORGFX_ETYPES_H
#include "gucefVECTORGFX_ETypes.h"
#define GUCEF_VECTORGFX_ETYPES_H
#endif /* GUCEF_VECTORGFX_ETYPES_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** the names of the properties that every element can have */
class GUCEF_VECTORGFX_PUBLIC_CPP CSceneProperties
{
    public:

    static const CORE::CString Parent;   /**< text: the id of the parent, empty for the top */
    static const CORE::CString Order;   /**< text: a CSceneOrderKey */
    static const CORE::CString Position;   /**< pair, relative to the parent */
    static const CORE::CString Size;   /**< pair; an element whose type measures itself has none */
    static const CORE::CString Layer;   /**< text: the id of a named layer */
    static const CORE::CString Locked;   /**< boolean: no tool changes the element */
    static const CORE::CString Visible;   /**< boolean */
    static const CORE::CString Name;
    static const CORE::CString Text;
    static const CORE::CString Fill;   /**< text: a colour or a name of the theme */
    static const CORE::CString Stroke;
    static const CORE::CString Outline;   /**< text: "solid", "dashed" or "thick" */
    static const CORE::CString ApplicationKey;   /**< text: a stable key of the application, which keeps ids over a rebuild */
    static const CORE::CString ApplicationData;   /**< node: stored and never read by the board */
    static const CORE::CString Zone;   /**< text: of an attachment, the zone of its node */
    static const CORE::CString TiedTo;   /**< text: the element a note follows */
    static const CORE::CString Source;   /**< node: the end of a connector (CBoardConnectorEnd) */
    static const CORE::CString Target;   /**< node: the end of a connector */
    static const CORE::CString ConnectionOrder;   /**< text: the place among the connections of an ordered output port */
    static const CORE::CString RouteStyle;   /**< text: EBoardRouteStyle */
    static const CORE::CString Marks;   /**< node: the marks that belong to the document */

    static const CORE::CString FileMembers;   /**< node: what a file has at the element and this version does not know, kept for the next file */

    /** Whether the name is one of these */
    static bool IsCommon( const CORE::CString& name );

    private:

    CSceneProperties( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSCENEPROPERTIES_H ? */
