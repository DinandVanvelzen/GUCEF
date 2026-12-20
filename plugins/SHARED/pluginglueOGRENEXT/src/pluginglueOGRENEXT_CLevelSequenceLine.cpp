/*
 *  pluginglueOGRENEXT: What the two Ogre lines do differently for the level sequence player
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
//      INCLUDES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreAnimation.h"
#include "OgreAnimationTrack.h"
#include "OgreHlmsManager.h"
#include "OgreRoot.h"
#include "OgreCamera.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCELINE_H
#include "pluginglueOGRE_CLevelSequenceLine.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCELINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCELINE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CDATABLOCKFACTORS_H
#include "pluginglueOGRENEXT_CDatablockFactors.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CDATABLOCKFACTORS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CDATABLOCKFACTORS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#include "pluginglueOGRENEXT_CGraphMaterialBinding.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_CGRAPHMATERIALBINDING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#include "pluginglueOGRENEXT_COgreNextGraphMaterials.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTGRAPHMATERIALS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

COgreNextHlmsPbs*
GetHlms( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    return GUCEF_NULL != root && GUCEF_NULL != root->getHlmsManager() ? COgreNextHlmsPbs::Get( root->getHlmsManager() ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The graph of the material of a track, NULL when it has none */
CGraphMaterialBinding*
FindBinding( const CORE::CString& material )
{GUCEF_TRACE;

    COgreNextHlmsPbs* hlms = GetHlms();
    const Ogre::HlmsDatablock* datablock = GUCEF_NULL != hlms ? hlms->getDatablock( Ogre::IdString( material.C_String() ) ) : GUCEF_NULL;
    return GUCEF_NULL != datablock ? hlms->GetGraphMaterials().GetBinding( *datablock ) : GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

Ogre::SceneNode*
CLevelSequenceLine::FindNode( Ogre::SceneManager& sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    const Ogre::SceneManager::SceneNodeList nodes = sceneManager.findSceneNodes( name.STL_String() );
    return nodes.empty() ? GUCEF_NULL : nodes.front();
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
CLevelSequenceLine::FindCamera( Ogre::SceneManager& sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    return sceneManager.findCameraNoThrow( Ogre::IdString( name.STL_String() ) );
}

/*-------------------------------------------------------------------------*/

void
CLevelSequenceLine::GetAnimatedNodes( Ogre::SceneManager& sceneManager, const CORE::CString& animation, TSceneNodeVector& nodes )
{GUCEF_TRACE;

    typedef Ogre::v1::Animation::NodeTrackList TTracks;
    if ( !sceneManager.hasAnimation( animation.STL_String() ) )
        return;
    const TTracks& tracks = sceneManager.getAnimation( animation.STL_String() )->_getNodeTrackList();
    for ( TTracks::const_iterator i=tracks.begin(); i!=tracks.end(); ++i )
    {
        Ogre::SceneNode* node = dynamic_cast< Ogre::SceneNode* >( (*i)->getAssociatedNode() );
        if ( GUCEF_NULL != node )
            nodes.push_back( node );
    }
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequenceLine::GetMaterialValue( const SFX::CLevelSequenceDefinition::SMaterialTrack& track, Float32 value[ 4 ] )
{GUCEF_TRACE;

    if ( !track.collection.IsNULLOrEmpty() )
    {
        COgreNextHlmsPbs* hlms = GetHlms();
        return GUCEF_NULL != hlms && hlms->GetGraphMaterials().GetCollectionValue( track.collection, track.parameter, value );
    }
    const CGraphMaterialBinding* binding = FindBinding( track.material );
    UInt32 width = 0;
    if ( GUCEF_NULL != binding )
        return binding->GetParameter( track.parameter, value, width );
    return CDatablockFactors::GetValue( track.material, track.parameter, value );
}

/*-------------------------------------------------------------------------*/

void
CLevelSequenceLine::SetMaterialValue( const SFX::CLevelSequenceDefinition::SMaterialTrack& track, const Float32 value[ 4 ] )
{GUCEF_TRACE;

    if ( !track.collection.IsNULLOrEmpty() )
    {
        COgreNextHlmsPbs* hlms = GetHlms();
        if ( GUCEF_NULL != hlms )
            hlms->GetGraphMaterials().SetCollectionValue( track.collection, track.parameter, value, 4 );
        return;
    }
    CGraphMaterialBinding* binding = FindBinding( track.material );
    if ( GUCEF_NULL != binding )
        binding->SetParameter( track.parameter, value, 4 );
    else
        CDatablockFactors::SetValue( track.material, track.parameter, value );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
