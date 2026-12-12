/*
 *  assetpluginUNREAL: The BSP model of a level read from an editor package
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODEL_H
#include "assetpluginUNREAL_CUnrealModel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMODEL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealModel::SNode::SNode( void )
    : iVertPool( -1 )
    , iSurf( -1 )
    , iVertexIndex( -1 )
    , componentIndex( 0 )
    , componentNodeIndex( 0 )
    , componentElementIndex( -1 )
    , numVertices( 0 )
    , flags( 0 )
{GUCEF_TRACE;

    plane[ 0 ] = plane[ 1 ] = plane[ 2 ] = plane[ 3 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CUnrealModel::SSurf::SSurf( void )
    : materialPath()
    , polyFlags( 0 )
    , pBase( -1 )
    , vNormal( -1 )
    , vTextureU( -1 )
    , vTextureV( -1 )
    , actorName()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealModel::SVertex::SVertex( void )
{GUCEF_TRACE;

    position[ 0 ] = position[ 1 ] = position[ 2 ] = 0.0f;
    tangentX[ 0 ] = tangentX[ 1 ] = tangentX[ 2 ] = 0.0f;
    tangentZ[ 0 ] = tangentZ[ 1 ] = tangentZ[ 2 ] = tangentZ[ 3 ] = 0.0f;
    uv[ 0 ] = uv[ 1 ] = 0.0f;
    lightMapUv[ 0 ] = lightMapUv[ 1 ] = 0.0f;
}

/*-------------------------------------------------------------------------*/

CUnrealModel::SElement::SElement( void )
    : mapBuildDataId()
    , materialPath()
    , nodes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealModel::SComponent::SComponent( void )
    : exportIndex( -1 )
    , componentIndex( -1 )
    , elements()
    , nodes()
    , hasLegacyLightMaps( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealModel::CUnrealModel( void )
    : name()
    , boundsRadius( 0.0 )
    , vectors()
    , points()
    , nodes()
    , surfs()
    , vertices()
    , components()
{GUCEF_TRACE;

    boundsOrigin[ 0 ] = boundsOrigin[ 1 ] = boundsOrigin[ 2 ] = 0.0;
    boundsExtent[ 0 ] = boundsExtent[ 1 ] = boundsExtent[ 2 ] = 0.0;
}

/*-------------------------------------------------------------------------*/

UInt32
CUnrealModel::GetTriangleCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<nodes.size(); ++i )
        if ( nodes[ i ].numVertices >= 3 )
            count += nodes[ i ].numVertices - 2;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealModel::IsEmpty( void ) const
{GUCEF_TRACE;

    return nodes.empty();
}

/*-------------------------------------------------------------------------*/

void
CUnrealModel::Clear( void )
{GUCEF_TRACE;

    *this = CUnrealModel();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
