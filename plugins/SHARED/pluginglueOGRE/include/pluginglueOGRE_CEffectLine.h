/*
 *  pluginglueOGRE: Generic GUCEF Ogre 'glue' module for functionality shared between plugins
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTLINE_H
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTLINE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreColourValue.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#include "pluginglueOGRE_ogreline.h"
#define GUCEF_PLUGINGLUE_OGRE_OGRELINE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_OGRELINE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#include "pluginglueOGRE_CEffectTarget.h"
#define GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTTARGET_H ? */

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT
  #ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPARTICLESTEPPING_H
  #include "pluginglueOGRENEXT_COgreNextParticleStepping.h"
  #define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPARTICLESTEPPING_H
  #endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTPARTICLESTEPPING_H ? */
#else
  #ifndef GUCEF_PLUGINGLUE_OGRE_COGREPARTICLESTEPPING_H
  #include "pluginglueOGRE_COgreParticleStepping.h"
  #define GUCEF_PLUGINGLUE_OGRE_COGREPARTICLESTEPPING_H
  #endif /* GUCEF_PLUGINGLUE_OGRE_COGREPARTICLESTEPPING_H ? */
#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#if GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT

/** Where the billboard sets, billboard chains and ribbon trails of the line are */
namespace OgreV1 = Ogre::v1;

class COgreNextGasVolume;

typedef Ogre::SubItem TEffectSubEntity;
typedef COgreNextParticleStepping TEffectParticleStepping;
typedef CIOgreNextParticleStepObserver TEffectParticleStepObserver;
typedef COgreNextGasVolume TEffectGasVolume;

#else

/** Where the billboard sets, billboard chains and ribbon trails of the line are */
namespace OgreV1 = Ogre;

class CGasVolumeRenderable;

typedef Ogre::SubEntity TEffectSubEntity;
typedef COgreParticleStepping TEffectParticleStepping;
typedef CIParticleStepObserver TEffectParticleStepObserver;
typedef CGasVolumeRenderable TEffectGasVolume;

#endif /* GUCEF_PLUGINGLUE_OGRECOMMON_IS_OGRENEXT ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What the sources of the effect player, which both Ogre lines compile, need of the Ogre line they are compiled for and
 *  what the two lines do differently. It is an internal class of the support library of each line, defined in
 *  pluginglueOGRE_CEffectLine.cpp for Ogre 1.x and in pluginglueOGRENEXT_CEffectLine.cpp for OgreNext.
 *
 *  The functions throw the exceptions of Ogre, unless their comment says otherwise.
 */
class CEffectLine
{
    public:

    /** The name and resource group of a material. The group of an Hlms datablock of OgreNext is empty: it is in none */
    class CMaterial
    {
        public:

        CMaterial( void ) : m_name(), m_group() {}

        void SetName( const CORE::CString& name ) { m_name = name; }
        const CORE::CString& GetName( void ) const { return m_name; }

        void SetGroup( const CORE::CString& group ) { m_group = group; }
        const CORE::CString& GetGroup( void ) const { return m_group; }

        private:

        CORE::CString m_name;
        CORE::CString m_group;
    };

    /** The change of a tint: a colour the material moves towards by a strength and glows with, and how much of it is gone */
    class CTint
    {
        public:

        CTint( void ) : m_colour( Ogre::ColourValue::White ), m_strength( 0.0f ), m_dissolve( 0.0f ) {}

        void SetColour( const Ogre::ColourValue& colour ) { m_colour = colour; }
        const Ogre::ColourValue& GetColour( void ) const { return m_colour; }

        /** 0..1 */
        void SetStrength( Float32 strength ) { m_strength = strength; }
        Float32 GetStrength( void ) const { return m_strength; }

        /** 0..1 */
        void SetDissolve( Float32 dissolve ) { m_dissolve = dissolve; }
        Float32 GetDissolve( void ) const { return m_dissolve; }

        private:

        Ogre::ColourValue m_colour;
        Float32 m_strength;
        Float32 m_dissolve;
    };

    /* scene objects */

    static Ogre::SceneNode* CreateNode( Ogre::SceneNode& parent, const CORE::CString& name );
    static Ogre::MovableObject* CreateParticleSystem( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& templateName );
    static Ogre::MovableObject* CreateBillboardSet( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& material );
    static Ogre::MovableObject* CreateBillboardChain( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& material );
    static Ogre::MovableObject* CreateRibbonTrail( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& material );
    static Ogre::MovableObject* CreateEntity( Ogre::SceneManager& sceneManager, const CORE::CString& name, const CORE::CString& mesh );
    static Ogre::MovableObject* CreateLight( Ogre::SceneManager& sceneManager, const CORE::CString& name );

    /** Loads a mesh from the group that holds it; false when there is none */
    static bool LoadMesh( const CORE::CString& mesh );

    /* transforms: up to date also when nothing was rendered since the node or a parent of it moved */

    static Ogre::Vector3 GetPosition( const Ogre::Node& node );
    static Ogre::Quaternion GetOrientation( const Ogre::Node& node );
    static Ogre::Vector3 GetScale( const Ogre::Node& node );
    static Ogre::Vector3 ToWorld( const Ogre::Node& node, const Ogre::Vector3& position );

    /** Updates the transform of the node and tells its listener (a ribbon trail that tracks it) */
    static void UpdateTrackedNode( Ogre::SceneNode& node );

    /* bounds: OgreNext culls with bounds that the billboard objects do not keep themselves */

    /** After a change of the billboards of a set, 'largestSize' being the largest width or height among them */
    static void UpdateBounds( OgreV1::BillboardSet& set, Float32 largestSize );

    /** After a change of the elements of a chain or trail */
    static void UpdateBounds( OgreV1::BillboardChain& chain );

    /* lights and cameras */

    /**
     *  Prepares a scene for the lights of effects, before the first one is made. In OgreNext a light without a shadow lights
     *  a scene through Forward+ only: clustered Forward+ is switched on when the application has not set up any
     */
    static void PrepareLights( Ogre::SceneManager& sceneManager );

    /** Makes the light a point light without shadows of the given range */
    static void SetUpPointLight( Ogre::Light& light, Float32 range );

    /** The first camera of the scene manager, NULL without one */
    static const Ogre::Camera* GetFirstCamera( const Ogre::SceneManager& sceneManager );

    /** The first visible directional light of the scene: the direction toward it and its colour in units of the diffuse colour of Ogre 1.x; false without one */
    static bool FindDirectionalLight( Ogre::SceneManager& sceneManager, Ogre::Vector3& toLight, Ogre::ColourValue& colour );

    /* sub entities and their materials */

    static UInt32 GetSubEntityCount( const TEffectEntity& entity );
    static TEffectSubEntity* GetSubEntity( TEffectEntity& entity, UInt32 index );

    /** The material the sub entity shows now */
    static void GetMaterial( const TEffectSubEntity& subEntity, CMaterial& material );

    /** The material the sub mesh of the sub entity names */
    static void GetMeshMaterial( const TEffectSubEntity& subEntity, CMaterial& material );

    /** False when there is no such material; the sub entity is then left as it is */
    static bool SetMaterial( TEffectSubEntity& subEntity, const CMaterial& material );

    /** Whether a material exists; an empty group is any group */
    static bool HasMaterial( const CMaterial& material );

    /** Makes the material that layers fall back to, unless it exists */
    static void MakeFallbackMaterial( const CORE::CString& name );

    /** Makes a clone of 'original' with the name of 'clone' (its group is set) in the state of the tint; false when there is no original */
    static bool MakeTintedClone( const CMaterial& original, const CTint& tint, CMaterial& clone );

    /** Makes a clone of 'original' with the name of 'clone' (its group is set) whose opacity is multiplied by 'alpha'; false when there is no original */
    static bool MakeFadedClone( const CMaterial& original, Float32 alpha, CMaterial& clone );

    /** Destroys a clone; one that is gone already is no error */
    static void DestroyClone( const CMaterial& clone );

    /* gas */

    /** A gas volume that is not created yet; deleted with GUCEF_DELETE */
    static TEffectGasVolume* NewGasVolume( Ogre::SceneManager& sceneManager, const CORE::CString& name );

    /* draw order of blended objects */

    /**
     *  Where an entity whose materials blend is drawn, given where it is drawn now. OgreNext draws the sky after the render
     *  queue groups of ordinary items and over everything that writes no depth: blended items go to a group after the sky
     */
    static UInt8 GetBlendedQueueGroup( UInt8 queueGroup );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEF_PLUGINGLUE_OGRECOMMON_LINE_NAMESPACE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CEFFECTLINE_H ? */
