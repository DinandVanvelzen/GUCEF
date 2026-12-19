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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreHlms.h>
#include <OgreHlmsListener.h>

#ifndef GUCEF_CORE_ETYPES_H
#include "gucefCORE_ETypes.h"
#define GUCEF_CORE_ETYPES_H
#endif /* GUCEF_CORE_ETYPES_H ? */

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
 *  A feature that adds something to a whole pass of the PBS of GUCEF: properties, textures and data in the pass buffer. The
 *  features are in the list of COgreNextHlmsListener, which calls them in the order of GetOrder().
 *
 *  The shader side of a feature is a piece file of the library folder of GUCEF. Its member of the pass buffer is a piece that
 *  GucefHooks_piece_all.any inserts in the same order.
 *
 *  Shaders of datablocks without an extension have the text of the stock HLMS. A feature that changes those too sets the property
 *  PassFeaturesProperty in the passes where it does.
 *
 *  What GetTextureCount() returns may depend on the properties of the pass only, those that SetPassProperties() sets included:
 *  it is asked with the properties of the pass for the binding and with those of the pass and the renderable for the shader,
 *  and a shader from the shader cache has the slots of the one that was compiled.
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextHlmsPassFeature
{
    public:

    /** The pass property that puts the pieces of the pass features into the shaders of all materials: "gucef_pass_features" */
    static const char* const PassFeaturesProperty;

    /** 'order' decides the place of the textures and of the pass data among those of the other features */
    COgreNextHlmsPassFeature( Int32 order );

    virtual ~COgreNextHlmsPassFeature();

    Int32 GetOrder( void ) const;

    /** Sets the properties of the pass with Ogre::Hlms::_setProperty() */
    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager );

    /** The number of textures that the feature binds in a pass with these properties */
    virtual UInt32 GetTextureCount( const Ogre::HlmsPropertyVec& properties, bool casterPass ) const;

    /** Tells the HLMS the names of the textures with Ogre::Hlms::_setTextureReg(); the first has the slot 'firstSlot' */
    virtual void SetTextureSlots( Ogre::Hlms& hlms, const Ogre::HlmsPropertyVec& properties, bool casterPass, Int32 firstSlot );

    /** Binds as many textures as GetTextureCount() said, from the slot 'firstSlot' */
    virtual void BindTextures( Ogre::CommandBuffer& commandBuffer, bool casterPass, UInt32 firstSlot );

    /** The size of the data in the pass buffer in bytes, a multiple of 16 */
    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const;

    /** Writes as many bytes as GetPassDataSize() said */
    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data );

    /**
     *  The directional lights of a pass in the order of the shaders, first those with a shadow map: at most 'maxCount' of them, of which
     *  the number is returned
     */
    static UInt32 GetDirectionalLights( const Ogre::CompositorShadowNode* shadowNode, Ogre::SceneManager& sceneManager, const Ogre::Light** lights, UInt32 maxCount );

    private:

    COgreNextHlmsPassFeature( const COgreNextHlmsPassFeature& src );              /**< not implemented */
    COgreNextHlmsPassFeature& operator=( const COgreNextHlmsPassFeature& src );   /**< not implemented */

    private:

    Int32 m_order;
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */
