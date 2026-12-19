/*
 *  animpluginOGRENEXT_TestApp: GUCEF test application for the animpluginOGRENEXT plugin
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTANIMRIGFIXTURE_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTANIMRIGFIXTURE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgrePrerequisites.h"
#include "OgreMesh.h"
#include "OgreMesh2.h"

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

#include "TestOgreNextAnimSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The test rig as an Ogre 1.x skeleton with the animation "Sway" (Hip moves, Spine turns about X, Head scales), a mesh
 *  of one triangle that uses the skeleton, and an Item of the mesh on a scene node. The mesh can have the poses "Smile"
 *  and "Blink"
 */
class CRigFixture
{
    public:

    CRigFixture( void );

    ~CRigFixture();

    bool Create( Ogre::SceneManager* sceneManager, const GUCEF::CORE::CString& name, bool withSkeleton, bool withPoses = false );

    void Destroy( void );

    Ogre::Item* GetItem( void ) const {GUCEF_TRACE; return m_item;}
    Ogre::SceneNode* GetNode( void ) const {GUCEF_TRACE; return m_node;}
    const GUCEF::ANIMATION::TSkeletonDefinitionPtr& GetDefinition( void ) const {GUCEF_TRACE; return m_definition;}
    GUCEF::ANIMPLUGINOGRENEXT::OgreV1Names::TOgreV1Skeleton* GetV1Skeleton( void ) const {GUCEF_TRACE; return m_skeleton.get();}
    GUCEF::ANIMPLUGINOGRENEXT::OgreV1Names::TOgreV1Animation* GetAnimation( void ) const {GUCEF_TRACE; return m_animation;}

    /** The local transform of a bone as Ogre-Next 1.x animates the skeleton at a time with a weight */
    GUCEF::MATH::TFloat32Transform3D
    ReferenceLocalAt( const char* boneName, GUCEF::Float32 time, GUCEF::Float32 weight ) const;

    private:

    CRigFixture( const CRigFixture& src );
    CRigFixture& operator=( const CRigFixture& src );

    void MakeSkeleton( void );

    void MakeV1Mesh( const Ogre::String& group, bool withPoses );

    private:

    Ogre::SceneManager* m_sceneManager;
    GUCEF::ANIMPLUGINOGRENEXT::OgreV1Names::TOgreV1SkeletonPtr m_skeleton;
    GUCEF::ANIMPLUGINOGRENEXT::OgreV1Names::TOgreV1Animation* m_animation;
    GUCEF::ANIMATION::TSkeletonDefinitionPtr m_definition;
    Ogre::v1::MeshPtr m_v1Mesh;
    Ogre::MeshPtr m_mesh;
    Ogre::Item* m_item;
    Ogre::SceneNode* m_node;
    GUCEF::CORE::CString m_name;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The name of the animation of the rig */
extern const char* const SwayName;

/** Shares an object made here as immutable */
template < typename T >
GUCEF::CORE::CTSharedPtr< const T, GUCEF::MT::CMutex >
ShareConst( T* object )
{GUCEF_TRACE;

    return GUCEF::CORE::CTSharedPtr< const T, GUCEF::MT::CMutex >( GUCEF::CORE::CTSharedPtr< T, GUCEF::MT::CMutex >( object ) );
}

/** The clip of the animation of the rig bound to the definition of the rig */
GUCEF::ANIMATION::TClipBindingPtr
BindSwayClip( const CRigFixture& rig, GUCEF::ANIMATION::TRotationBlendMode& mode );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTANIMRIGFIXTURE_H ? */
