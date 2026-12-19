/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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
#ifndef GUCEF_ASSETPLUGIN_USD_CUSDVERTEXWELDER_H
#define GUCEF_ASSETPLUGIN_USD_CUSDVERTEXWELDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the vertices of a mesh that is built from the corners of its faces: corners with the same values (the same
 *  point, normal, texture coordinates and colour) are one vertex.
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdVertexWelder
{
    public:

    explicit CUsdVertexWelder( UInt32 tupleSize );

    /** The index of the vertex with the values of the tuple; a new vertex when there is none yet ('added' tells) */
    UInt32 GetOrAdd( const UInt32* tuple, bool& added );

    UInt32 GetCount( void ) const;

    const UInt32* GetTuple( UInt32 index ) const;

    private:

    UInt64 Hash( const UInt32* tuple ) const;

    UInt32 m_tupleSize;
    GUCEF::vector< UInt32 > m_tuples;
    GUCEF::vector< Int32 > m_next;
    GUCEF::map< UInt64, Int32 > m_heads;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDVERTEXWELDER_H ? */
