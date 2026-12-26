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
    : m_indices()
    , m_sourceTriangles( 0 )
    , m_targetTriangles( 0 )
    , m_triangles( 0 )
    , m_deviation( -1.0f )
    , m_cards( 0 )
    , m_addedVertices( 0 )
    , m_crossedSeams( false )
    , m_movedVertices( 0 )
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

    CORE::CString text = CORE::UInt32ToString( m_sourceTriangles ) + " to " + CORE::UInt32ToString( m_triangles ) + " triangles";
    if ( m_targetTriangles > 0 && m_triangles > m_targetTriangles + m_targetTriangles / 20 + 2 )
        text += " (" + CORE::UInt32ToString( m_targetTriangles ) + " were asked for: the surface allows no more)";
    if ( m_deviation >= 0.0f )
        text += ", the surface moved up to " + CORE::FloatToString( m_deviation );
    if ( m_cards > 0 )
        text += ", " + CORE::UInt32ToString( m_cards ) + " cards of foliage keep their place";
    if ( m_crossedSeams )
        text += ", over hard edges or seams of the texture";
    if ( m_movedVertices > 0 )
        text += ", " + CORE::UInt32ToString( m_movedVertices ) + " vertices moved to fit the surface";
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
