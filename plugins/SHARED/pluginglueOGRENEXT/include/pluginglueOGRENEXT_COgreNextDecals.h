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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDECALS_H
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDECALS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#include "pluginglueOGRENEXT_macros.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_MACROS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#include "pluginglueOGRENEXT_COgreNextHlmsPassFeature.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPASSFEATURE_H ? */

#include "OgrePrerequisites.h"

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

class COgreNextHlmsPbs;

/**
 *  What the decals of OgreNext do not have by themselves (GucefDecals_piece_all.any): an order, an opacity, fades by the angle of the surface, the distance,
 *  the size on the screen and the time, what of the surface they change, and which surfaces they leave out.
 *
 *  Decals without settings are drawn first and as the stock HLMS does it, except that a decal replaces the normal of those below it by its opacity
 *  where the stock HLMS adds them. A scene without decals that have settings has the shaders of the stock HLMS. A surface leaves out the decals when its
 *  record says so (COgreNextObjectData::FLAG_NO_DECALS) or when it shares no layer with the decal.
 *
 *  The number of the settings is in the upper bits of Ogre::Decal::mIgnoreDiffuseAlpha: Decal::setIgnoreAlphaDiffuse() must not be used on a decal with
 *  settings.
 *
 *  The HLMS has one (COgreNextHlmsPbs::GetDecals()). A decal has to stay until Remove(). Use from the thread that renders
 */
class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP COgreNextDecals : public COgreNextHlmsPassFeature
{
    public:

    static const Int32 Order = 560;
    static const UInt32 MaxDecals = 1024;

    /** What a decal changes, with the values of ASSETCONVERTER::CAssetDecal::EAffects */
    enum EAffects
    {
        AFFECTS_COLOUR = 1,
        AFFECTS_NORMAL = 2,
        AFFECTS_ROUGHNESS = 4,
        AFFECTS_METALNESS = 8,
        AFFECTS_EMISSION = 32,
        AFFECTS_ALL = 63
    };

    class GUCEF_PLUGINGLUE_OGRENEXT_EXPORT_CPP CSettings
    {
        public:

        CSettings( void );

        Int32 sortOrder;                /**< a higher one is drawn on top; those with the same one in the order in which they came */
        Float32 opacity;
        Float32 startAngle;             /**< degrees between the axis of the decal and the normal of the surface where the fade starts, 180 for none */
        Float32 endAngle;               /**< where nothing is left */
        Float32 uvScale[ 2 ];           /**< the part of the picture that the decal shows */
        Float32 uvOffset[ 2 ];
        Float32 drawDistance;           /**< 0 for none */
        Float32 fadeScale;              /**< the part of the distance before the fade starts */
        Float32 fadeScreenSize;         /**< the decal fades below this part of the height of the picture and is gone at half of it, 0 for none */
        Float32 fadeStartDelay;         /**< seconds after Set() */
        Float32 fadeDuration;           /**< seconds, 0 for none */
        UInt32 affects;                 /**< bits of EAffects */
        UInt32 layers;                  /**< the first 8 bits are used */
        bool affectsTransparent;        /**< also materials with alpha blending */
        bool multiplies;                /**< the colour of the surface is multiplied by that of the decal, and nothing else changes */
        bool ignoresAlphaDiffuse;       /**< the alpha of the base colour does not count for the normal and the emission */
    };

    explicit COgreNextDecals( COgreNextHlmsPbs& hlms );

    virtual ~COgreNextDecals();

    /** Gives a decal settings or new ones. False when there are MaxDecals with settings */
    bool Set( Ogre::Decal& decal, const CSettings& settings );

    /** NULL for a decal without settings */
    const CSettings* Get( const Ogre::Decal& decal ) const;

    void Remove( Ogre::Decal& decal );

    /** Forgets all decals, without a change to them */
    void Clear( void );

    UInt32 GetCount( void ) const;

    /** What the fades by distance, size and time leave of a decal for a camera */
    static Float32 GetFade( const CSettings& settings, Float32 distance, Float32 radius, Float32 tangentHalfFov, Float32 seconds );

    virtual void SetPassProperties( Ogre::Hlms& hlms, const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) GUCEF_VIRTUAL_OVERRIDE;

    virtual UInt32 GetPassDataSize( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void WritePassData( const Ogre::CompositorShadowNode* shadowNode, bool casterPass, bool dualParaboloid, Ogre::SceneManager& sceneManager, Float32* data ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    class CEntry
    {
        public:

        CEntry( void );

        Ogre::Decal* decal;
        CSettings settings;
        UInt64 startMilliseconds;
    };
    typedef GUCEF::vector< CEntry > TEntryVector;

    /** The number of settings that the shaders have room for: 16, 64, 256 or 1024 */
    UInt32 GetCapacity( void ) const;

    /** Tells the decals from 'first' on their numbers */
    void WriteNumbers( size_t first );

    size_t Find( const Ogre::Decal& decal ) const;

    COgreNextDecals( const COgreNextDecals& src );              /**< not implemented */
    COgreNextDecals& operator=( const COgreNextDecals& src );   /**< not implemented */

    private:

    COgreNextHlmsPbs* m_hlms;
    TEntryVector m_entries;     /**< in the order in which they are drawn */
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

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTDECALS_H ? */
