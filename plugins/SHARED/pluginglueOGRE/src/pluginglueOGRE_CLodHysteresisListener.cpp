/*
 *  pluginglueOGRE: applies the LOD hysteresis of meshes to the mesh LOD changes of Ogre entities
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

#include "OgreEntity.h"
#include "OgreMesh.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CLODHYSTERESISLISTENER_H
#include "pluginglueOGRE_CLodHysteresisListener.h"
#define GUCEF_PLUGINGLUE_OGRE_CLODHYSTERESISLISTENER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLODHYSTERESISLISTENER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLodHysteresisListener::CLodHysteresisListener( void )
    : Ogre::LodListener()
    , m_meshHysteresis()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CLodHysteresisListener::~CLodHysteresisListener()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLodHysteresisListener::SetMeshHysteresis( const CORE::CString& meshName, Float32 hysteresis )
{GUCEF_TRACE;

    m_meshHysteresis[ meshName ] = hysteresis;
}

/*-------------------------------------------------------------------------*/

void
CLodHysteresisListener::SetMeshLevelHysteresis( const CORE::CString& meshName, const TFloat32Vector& levelHysteresis )
{GUCEF_TRACE;

    m_levelHysteresis[ meshName ] = levelHysteresis;
}

/*-------------------------------------------------------------------------*/

bool
CLodHysteresisListener::SetMeshLodDocument( const CORE::CString& meshName, const CORE::CDataNode& document )
{GUCEF_TRACE;

    if ( !document.GetAttributeValueOrChildValueByName( "format" ).AsString().Equals( "meshlod", false ) ||
         1 != document.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0 ) )
        return false;

    TFloat32Vector hysteresis;
    const CORE::CDataNode* levels = document.FindChild( "levels" );
    if ( GUCEF_NULL != levels )
    {
        for ( CORE::CDataNode::const_iterator l = levels->ConstBegin(); l != levels->ConstEnd(); ++l )
        {
            const UInt32 lod = (*l)->GetAttributeValueOrChildValueByName( "lod" ).AsUInt32( 0 );
            if ( 0 == lod || lod >= MaxLevels )
                continue;
            if ( hysteresis.size() <= lod )
                hysteresis.resize( lod + 1, 0.0f );
            hysteresis[ lod ] = (*l)->GetAttributeValueOrChildValueByName( "hysteresis" ).AsFloat32( 0.0f );
        }
    }
    m_levelHysteresis[ meshName ] = hysteresis;
    m_minLod[ meshName ] = document.GetAttributeValueOrChildValueByName( "minLod" ).AsUInt32( 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLodHysteresisListener::RemoveMeshHysteresis( const CORE::CString& meshName )
{GUCEF_TRACE;

    bool removed = 0 != m_meshHysteresis.erase( meshName );
    removed = 0 != m_levelHysteresis.erase( meshName ) || removed;
    removed = 0 != m_minLod.erase( meshName ) || removed;
    return removed;
}

/*-------------------------------------------------------------------------*/

Float32
CLodHysteresisListener::GetMeshHysteresis( const CORE::CString& meshName ) const
{GUCEF_TRACE;

    TMeshHysteresisMap::const_iterator i = m_meshHysteresis.find( meshName );
    return m_meshHysteresis.end() != i ? i->second : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
CLodHysteresisListener::GetLevelHysteresis( const CORE::CString& meshName, UInt32 level ) const
{GUCEF_TRACE;

    TMeshLevelHysteresisMap::const_iterator i = m_levelHysteresis.find( meshName );
    if ( m_levelHysteresis.end() != i && level < i->second.size() )
        return i->second[ level ];
    return GetMeshHysteresis( meshName );
}

/*-------------------------------------------------------------------------*/

UInt32
CLodHysteresisListener::GetMeshMinLod( const CORE::CString& meshName ) const
{GUCEF_TRACE;

    TMeshMinLodMap::const_iterator i = m_minLod.find( meshName );
    return m_minLod.end() != i ? i->second : 0;
}

/*-------------------------------------------------------------------------*/

Ogre::ushort
CLodHysteresisListener::ResolveLevel( const CORE::CString& meshName, const Ogre::Real* levelValues, Ogre::ushort levelCount, Ogre::ushort previousLevel, Ogre::ushort proposedLevel, Ogre::Real lodValue ) const
{GUCEF_TRACE;

    // a level that is more detailed is shown at once, as is a level that does not change
    if ( levelCount < 2 || GUCEF_NULL == levelValues || proposedLevel <= previousLevel || proposedLevel >= levelCount || previousLevel >= levelCount )
        return proposedLevel;
    if ( m_meshHysteresis.empty() && m_levelHysteresis.empty() )
        return proposedLevel;

    const bool largerIsSimpler = levelValues[ 0 ] < levelValues[ 1 ];
    Ogre::ushort result = previousLevel;
    for ( Ogre::ushort level = previousLevel + 1; level <= proposedLevel; ++level )
    {
        const Float32 hysteresis = GetLevelHysteresis( meshName, level );
        const Ogre::Real start = levelValues[ level ];
        const bool passed = largerIsSimpler ? lodValue >= start * ( 1.0f + hysteresis ) : lodValue * ( 1.0f + hysteresis ) <= start;
        if ( !passed )
            break;
        result = level;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CLodHysteresisListener::prequeueEntityMeshLodChanged( Ogre::EntityMeshLodChangedEvent& evt )
{GUCEF_TRACE;

    if ( GUCEF_NULL == evt.entity || evt.newLodIndex <= evt.previousLodIndex )
        return false;
    const Ogre::MeshPtr& mesh = evt.entity->getMesh();
    if ( !mesh )
        return false;
    const Ogre::ushort levelCount = mesh->getNumLodLevels();
    if ( levelCount < 2 || levelCount > MaxLevels )
        return false;

    Ogre::Real values[ MaxLevels ];
    for ( Ogre::ushort i=0; i<levelCount; ++i )
        values[ i ] = mesh->getLodLevel( i ).value;
    evt.newLodIndex = ResolveLevel( CORE::CString( mesh->getName() ), values, levelCount, evt.previousLodIndex, evt.newLodIndex, evt.lodValue );
    return false;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
