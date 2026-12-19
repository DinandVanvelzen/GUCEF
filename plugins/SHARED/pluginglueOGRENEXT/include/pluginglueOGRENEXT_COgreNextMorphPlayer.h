/*
 *  pluginglueOGRENEXT: Support library of the OgreNext plugin set: OgreNext Root setup, log, plugin loading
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMORPHPLAYER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMORPHPLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"   /* forward declares the Ogre classes, which live in a build dependent namespace of OgreNext */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The weights of the morph targets of items: the weights at rest, the clips of the weights and the weights an application sets.
 *  OgreNext draws the poses of a mesh with a weight per pose and has no animation of its own for them.
 *
 *  The data of a node is the 'morph' object of a cooked .scene.gucef.json: 'targets' (names, which are the names of the poses),
 *  'weights' (at rest) and 'animations' ('name' "<clip>/<node>", 'length', 'loop' and 'keys' with 'time' and 'weights').
 *
 *  Use from the thread that renders. Update() allocates nothing.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextMorphPlayer
{
    public:

    typedef GUCEF::vector< Ogre::Item* > TItemVector;

    COgreNextMorphPlayer( void );

    ~COgreNextMorphPlayer();

    /**
     *  Adds a node with the items that show it and gives them the weights at rest. Nodes added with the same 'morph' object share its
     *  keys, so the object stays where it is until Clear(). False with the reason in 'problem' when no item has one of the poses.
     */
    bool AddNode( const CORE::CString& nodeName, const TItemVector& items, const CORE::CDataNode& morph, CORE::CString& problem );

    /** Forgets every node. The items are not touched; call it before they go */
    void Clear( void );

    UInt32 GetNodeCount( void ) const;

    /** The names of the clips, each once */
    void GetClipNames( CORE::CString::StringVector& names ) const;

    /** Starts a clip on every node that has it, from its begin; it repeats when the clip loops. False when no node has it */
    bool Play( const CORE::CString& clipName );

    /** Ends what the nodes play and gives them the weights at rest */
    void Stop( void );

    bool IsPlaying( void ) const;

    /**
     *  Gives every node that has the clip the weights the clip has at a time, for an application that keeps the time itself (a scrub,
     *  the player of a skeleton). It ends what those nodes play. A clip that loops repeats, another clip keeps its first and last
     *  weights outside of its length. 'influence' is the part of the sampled weights: below 1 they are blended with the weights the
     *  node has, so a cross fade samples the clip that goes and then the one that comes. False when no node has the clip.
     */
    bool Sample( const CORE::CString& clipName, Float32 time, Float32 influence = 1.0f );

    /** The names of the targets of the first node with the name. False when there is no such node */
    bool GetTargetNames( const CORE::CString& nodeName, CORE::CString::StringVector& names ) const;

    /** The weight of a target of the nodes with the name, until a clip or Stop() sets another. False when there is none */
    bool SetWeight( const CORE::CString& nodeName, const CORE::CString& targetName, Float32 weight );

    /** The weight that a target of the first node with the name has. False when there is none */
    bool GetWeight( const CORE::CString& nodeName, const CORE::CString& targetName, Float32& weight ) const;

    /** Advances the clips that play. A clip that does not loop keeps its last weights */
    void Update( Float32 deltaSeconds );

    private:

    class CTrack;
    class CTargets;
    class CNode;

    const CTargets* GetTargets( const CORE::CDataNode& morph );

    COgreNextMorphPlayer( const COgreNextMorphPlayer& src );             /**< not implemented */
    COgreNextMorphPlayer& operator=( const COgreNextMorphPlayer& src );  /**< not implemented */

    private:

    GUCEF::vector< CTargets* > m_targets;
    GUCEF::vector< CNode* > m_nodes;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRENEXT */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMORPHPLAYER_H ? */
