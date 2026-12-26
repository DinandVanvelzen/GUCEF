/*
 *  gucefVECTORGFX: the order of the connections of a port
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

#ifndef GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H
#define GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H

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

class CSceneDocument;
class CSceneOperation;

/*-------------------------------------------------------------------------*/

/**
 *  Changes the order of the connections of an ordered output port. It is stated by keys of the connections and never
 *  follows from positions; no function here moves an element.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CBoardConnectionOrder
{
    public:

    /** 1 for the first; 0 when the port is not ordered or has one connection only. A connection of an ordered port has a key, any other has none */
    static UInt32 GetNumber( const CSceneDocument& document, UInt64 connectorId );

    /** The others shift. False when it has the number already or has none */
    static bool MakeMoveTo( const CSceneDocument& document, UInt64 connectorId, UInt32 number, CSceneOperation& batch );

    /** A new connection is the last one */
    static CORE::CString MakeKeyForNew( const CSceneDocument& document, UInt64 elementId, const CORE::CString& portId );

    private:

    CBoardConnectionOrder( void );     /**< not implemented: static functions only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CBOARDCONNECTIONORDER_H ? */
