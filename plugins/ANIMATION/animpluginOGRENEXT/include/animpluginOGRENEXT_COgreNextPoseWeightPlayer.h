/*
 *  animpluginOGRENEXT: GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEWEIGHTPLAYER_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEWEIGHTPLAYER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMORPHPLAYER_H
#include "pluginglueOGRENEXT_COgreNextMorphPlayer.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMORPHPLAYER_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTMORPHPLAYER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#include "animpluginOGRENEXT_macros.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION { class CAnimationPlayer; }
namespace ANIMPLUGINOGRENEXT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The pose weights (morph targets) of one item, played with its animation: a pose weight clip is sampled at the clip time
 *  of the skeletal clip with the same name, so the face and the body of a character stay together at any speed, loop mode
 *  and seek. The weights go to the poses of the sub items (Ogre::SubItem::setPoseWeight), one weight for the poses of all
 *  sub items with the name.
 *
 *  The clips and names are the 'morph' object of a node of a cooked .scene.gucef.json; its reading and its curves are those
 *  of PLUGINGLUE::OGRENEXT::COgreNextMorphPlayer, which plays the nodes of a whole scene on a clock of its own.
 *
 *  Use from the thread that renders. The functions that are called per frame (Follow, SampleClip, SetWeight) allocate
 *  nothing. Detach(), or destroy it, before the item is destroyed.
 */
class GUCEF_ANIMPLUGIN_OGRENEXT_EXPORT_CPP COgreNextPoseWeightPlayer
{
    public:

    /** The index that FindWeight() gives for a name that is not a weight */
    static const Int32 InvalidWeight;

    COgreNextPoseWeightPlayer( void );

    ~COgreNextPoseWeightPlayer();

    /** Gives the item the weights at rest. The data is copied. False with the reason in 'problem' when the item has none of the poses */
    bool Attach( Ogre::Item& item, const CORE::CDataNode& morph, CORE::CString& problem );

    /** Gives the item the weights at rest and forgets it */
    void Detach( void );

    bool IsAttached( void ) const;

    UInt32 GetWeightCount( void ) const;

    const CORE::CString& GetWeightName( UInt32 index ) const;

    /** Exact name first, then the part after the last '/' or '.' of the given name; InvalidWeight when there is none */
    Int32 FindWeight( const CORE::CString& name ) const;

    /** Sets a weight until a clip sets another; false when the index is not a weight */
    bool SetWeight( UInt32 index, Float32 weight );

    Float32 GetWeight( UInt32 index ) const;

    void GetClipNames( CORE::CString::StringVector& names ) const;

    bool HasClip( const CORE::CString& clipName ) const;

    /**
     *  Sets the weights that a clip has at a time in seconds. An 'influence' below 1 blends them with the weights the item has:
     *  a cross fade samples the clip that goes and then the one that comes with its share. False when there is no such clip
     */
    bool SampleClip( const CORE::CString& clipName, Float32 time, Float32 influence = 1.0f );

    /** Samples the clip with the name of the clip the player is bound to, at its position. False when there is no such clip */
    bool Follow( const ANIMATION::CAnimationPlayer& player, Float32 influence = 1.0f );

    private:

    COgreNextPoseWeightPlayer( const COgreNextPoseWeightPlayer& src );              /**< not implemented */
    COgreNextPoseWeightPlayer& operator=( const COgreNextPoseWeightPlayer& src );   /**< not implemented */

    private:

    PLUGINGLUE::OGRENEXT::COgreNextMorphPlayer m_morphs;    /**< one node with an empty name */
    CORE::CString::StringVector m_names;
    CORE::CString::StringVector m_clipNames;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMPLUGINOGRENEXT */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_COGRENEXTPOSEWEIGHTPLAYER_H ? */
