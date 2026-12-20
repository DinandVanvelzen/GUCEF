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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSLISTENER_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSLISTENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreHlmsListener.h>

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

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
 *  The listener of the PBS and of the Unlit of GUCEF. An HLMS has one listener; this one passes the calls to an ordered list of features, so
 *  that more than one can add to a pass.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextHlmsListener : public Ogre::HlmsListener
{
    public:

    COgreNextHlmsListener( void );

    virtual ~COgreNextHlmsListener();

    /** Adds a feature, which stays with the caller and has to be removed before it is destroyed. Not during a frame */
    void AddFeature( COgreNextHlmsPassFeature& feature );

    void RemoveFeature( COgreNextHlmsPassFeature& feature );

    UInt32 GetFeatureCount( void ) const;

    /** Tells each feature its first slot; 'endSlot' is the slot behind the textures of all features */
    void SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 endSlot );

    /** The slot from which the textures are bound when the HLMS names none, as the Unlit does (default 0) */
    void SetFirstTextureSlot( UInt32 slot );

    /** Asks the features how many textures they have in the pass with these properties, for the binding of the textures */
    void BeginPass( const Ogre::HlmsPropertyVec& passProperties, bool casterPass );

    virtual Ogre::uint16 getNumExtraPassTextures( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void preparePassHash( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager* sceneManager, Ogre::Hlms* hlms ) GUCEF_VIRTUAL_OVERRIDE;

    virtual Ogre::uint32 getPassBufferSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager* sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual float* preparePassBuffer( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager* sceneManager, float* passBufferPtr ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void hlmsTypeChanged( bool casterPass, Ogre::CommandBuffer* commandBuffer, const Ogre::HlmsDatablock* datablock, size_t texUnit ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::vector< COgreNextHlmsPassFeature* >  TFeatureVector;
    typedef GUCEF::vector< UInt32 >                     TCountVector;

    COgreNextHlmsListener( const COgreNextHlmsListener& src );              /**< not implemented */
    COgreNextHlmsListener& operator=( const COgreNextHlmsListener& src );   /**< not implemented */

    private:

    TFeatureVector m_features;
    TCountVector m_textureCounts;   /**< for each feature the number of textures in the pass that is drawn */
    UInt32 m_firstTextureSlot;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSLISTENER_H ? */
