/*
 *  pluginglueOGRE: What the two Ogre lines do differently for the level sequence player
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
#include "OgreCamera.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCELINE_H
#include "pluginglueOGRE_CLevelSequenceLine.h"
#define GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCELINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CLEVELSEQUENCELINE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALFACTORS_H
#include "pluginglueOGRE_CMaterialFactors.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALFACTORS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALFACTORS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#include "pluginglueOGRE_CMaterialGraphUniforms.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                      //
//                                                                         //
//-------------------------------------------------------------------------*/

Ogre::SceneNode*
CLevelSequenceLine::FindNode( Ogre::SceneManager& sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    return sceneManager.getSceneNode( name.STL_String(), false );
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
CLevelSequenceLine::FindCamera( Ogre::SceneManager& sceneManager, const CORE::CString& name )
{GUCEF_TRACE;

    return sceneManager.hasCamera( name.STL_String() ) ? sceneManager.getCamera( name.STL_String() ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CLevelSequenceLine::GetAnimatedNodes( Ogre::SceneManager& sceneManager, const CORE::CString& animation, TSceneNodeVector& nodes )
{GUCEF_TRACE;

    typedef Ogre::Animation::NodeTrackList TTracks;
    if ( !sceneManager.hasAnimation( animation.STL_String() ) )
        return;
    const TTracks& tracks = sceneManager.getAnimation( animation.STL_String() )->_getNodeTrackList();
    for ( TTracks::const_iterator i=tracks.begin(); i!=tracks.end(); ++i )
    {
        Ogre::SceneNode* node = dynamic_cast< Ogre::SceneNode* >( i->second->getAssociatedNode() );
        if ( GUCEF_NULL != node )
            nodes.push_back( node );
    }
}

/*-------------------------------------------------------------------------*/

bool
CLevelSequenceLine::GetMaterialValue( const SFX::CLevelSequenceDefinition::SMaterialTrack& track, Float32 value[ 4 ] )
{GUCEF_TRACE;

    if ( track.collection.IsNULLOrEmpty() )
        return CMaterialGraphUniforms::GetMaterialParameter( track.material, track.parameter, value ) || CMaterialFactors::GetValue( track.material, track.parameter, value );
    return COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry().GetValue( track.collection, track.parameter, value );
}

/*-------------------------------------------------------------------------*/

void
CLevelSequenceLine::SetMaterialValue( const SFX::CLevelSequenceDefinition::SMaterialTrack& track, const Float32 value[ 4 ] )
{GUCEF_TRACE;

    if ( track.collection.IsNULLOrEmpty() )
    {
        if ( !CMaterialGraphUniforms::SetMaterialParameter( track.material, track.parameter, value ) )
            CMaterialFactors::SetValue( track.material, track.parameter, value );
    }
    else
        COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry().SetVector( track.collection, track.parameter, value );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
