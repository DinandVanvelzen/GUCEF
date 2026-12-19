/*
 *  assetpluginMAYA: CMayaSkinReader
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

#ifndef GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H
#include "assetpluginMAYA_CMayaNode.h"
#define GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H
#endif /* GUCEF_ASSETPLUGIN_MAYA_CMAYANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "assetpluginMAYA_CMayaSkinReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAYA {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMayaSkinReader::CMayaSkinReader( const CMayaScene& scene, const CMayaConnectionIndex& connections )
    : m_scene( scene )
    , m_connections( connections )
    , m_skinCluster( -1 )
    , m_influenceNodes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMayaSkinReader::~CMayaSkinReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CMayaSkinReader::Open( UInt32 skinCluster )
{GUCEF_TRACE;

    m_skinCluster = (Int32) skinCluster;
    m_influenceNodes.clear();
    const CMayaConnectionIndex::TIndexVector& into = m_connections.GetInto( skinCluster );
    for ( size_t c=0; c<into.size(); ++c )
    {
        const CMayaConnection& connection = m_connections.Get( into[ c ] );
        if ( connection.GetDestinationKey() != "ma" || connection.GetDestinationIndex() < 0 || connection.GetDestinationIndex() > 4095 )
            continue;
        if ( m_influenceNodes.size() <= (size_t) connection.GetDestinationIndex() )
            m_influenceNodes.resize( (size_t) connection.GetDestinationIndex() + 1, -1 );
        m_influenceNodes[ (size_t) connection.GetDestinationIndex() ] = connection.GetSourceNode();
    }
    return !m_influenceNodes.empty();
}

/*-------------------------------------------------------------------------*/

UInt32 CMayaSkinReader::GetInfluenceCount( void ) const {GUCEF_TRACE; return (UInt32) m_influenceNodes.size(); }
Int32 CMayaSkinReader::GetInfluenceNode( UInt32 influence ) const {GUCEF_TRACE; return influence < m_influenceNodes.size() ? m_influenceNodes[ influence ] : -1; }

/*-------------------------------------------------------------------------*/

bool
CMayaSkinReader::GetInverseBind( UInt32 influence, MATH::TFloat32Matrix4D& matrix ) const
{GUCEF_TRACE;

    const CMayaAttribute* binds = m_skinCluster >= 0 ? m_scene.GetNode( (UInt32) m_skinCluster ).FindAttribute( "pm" ) : GUCEF_NULL;
    if ( GUCEF_NULL == binds || binds->GetComponentCount() < 16 || influence >= binds->GetElementCount() )
        return false;
    Float32 values[ 16 ];
    for ( UInt32 v=0; v<16; ++v )
        values[ v ] = (Float32) binds->GetNumber( influence, v, 0.0 );
    // the numbers are the rows of a matrix for row vectors: read as columns they are the matrix for column vectors
    matrix = MATH::TFloat32Matrix4D::FromColumnMajor( values );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMayaSkinReader::GetWeights( UInt32 point, GUCEF::vector< UInt32 >& influences, GUCEF::vector< Float32 >& weights ) const
{GUCEF_TRACE;

    influences.clear();
    weights.clear();
    if ( m_skinCluster < 0 )
        return;
    const CMayaAttribute* list = m_scene.GetNode( (UInt32) m_skinCluster ).FindAttribute( "wl[" + CORE::UInt32ToString( point ) + "].w" );
    if ( GUCEF_NULL == list )
        return;
    for ( UInt32 i=0; i<list->GetElementCount(); ++i )
    {
        const Float64 weight = list->GetNumber( i, 0, 0.0 );
        if ( weight > 0.0 )
        {
            influences.push_back( i );
            weights.push_back( (Float32) weight );
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAYA */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
