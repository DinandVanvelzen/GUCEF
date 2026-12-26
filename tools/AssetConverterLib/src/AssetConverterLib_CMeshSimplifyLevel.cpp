/*
 *  AssetConverterLib: the triangles of a reduced level of a mesh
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CMeshSimplifyLevel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMeshSimplifyLevel::CMeshSimplifyLevel( void )
    : indices()
    , sourceTriangles( 0 )
    , targetTriangles( 0 )
    , triangles( 0 )
    , deviation( -1.0f )
    , sourceCards( 0 )
    , cards( 0 )
    , addedVertices( 0 )
    , crossedSeams( false )
    , movedVertices( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMeshSimplifyLevel::~CMeshSimplifyLevel()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CMeshSimplifyLevel::Clear( void )
{GUCEF_TRACE;

    *this = CMeshSimplifyLevel();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMeshSimplifyLevel::ToString( void ) const
{GUCEF_TRACE;

    CORE::CString text = CORE::UInt32ToString( sourceTriangles ) + " to " + CORE::UInt32ToString( triangles ) + " triangles";
    if ( targetTriangles > 0 && triangles > targetTriangles + targetTriangles / 20 + 2 )
        text += " (" + CORE::UInt32ToString( targetTriangles ) + " were asked for: the surface allows no more)";
    if ( deviation >= 0.0f )
        text += ", the surface moved up to " + CORE::FloatToString( deviation );
    if ( sourceCards > 0 )
        text += ", " + CORE::UInt32ToString( sourceCards ) + " to " + CORE::UInt32ToString( cards ) + " cards of foliage";
    if ( crossedSeams )
        text += ", over hard edges or seams of the texture";
    if ( movedVertices > 0 )
        text += ", " + CORE::UInt32ToString( movedVertices ) + " vertices moved to fit the surface";
    return text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
