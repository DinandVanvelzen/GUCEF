/*
 *  animpluginOGRENEXT_TestApp: tests of the GUCEF plugin joining gucefANIMATION and Ogre-Next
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

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTCROWDARTICLE_H
#define GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTCROWDARTICLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIPBAKER_H
#include "animpluginOGRENEXT_CCrowdClipBaker.h"
#define GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIPBAKER_H
#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_CCROWDCLIPBAKER_H ? */

#include "OgreMesh2.h"
#include "OgreHlmsPbsDatablock.h"

#ifndef GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#include "animpluginOGRE_COgreSkeletonImporter.h"
#define GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_COGRESKELETONIMPORTER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A test article for crowds: a jointed figure of 40 bones and about 1.8 units high, made of tapered tubes, with a colour and a normal texture. 'kind' changes its proportions and its
 *  colours. Its three clips are "Rest" and "Stride", looped, and "Reach", which is not.
 */
class CCrowdArticle
{
    public:

    static const GUCEF::UInt32 BoneCount = 40;
    static const GUCEF::UInt32 LevelCount = 4;
    static const GUCEF::UInt32 ClipCount = 3;

    CCrowdArticle( void );

    ~CCrowdArticle();

    /** The mesh gets the levels of detail from 'firstLevel' to 'lastLevel' of about 9500, 2400, 800 and 400 triangles */
    bool Create( GUCEF::UInt32 kind, GUCEF::UInt32 firstLevel = 0, GUCEF::UInt32 lastLevel = LevelCount - 1 );

    void Destroy( void );

    const Ogre::MeshPtr& GetMesh( void ) const {GUCEF_TRACE; return m_mesh;}

    Ogre::HlmsPbsDatablock* GetDatablock( void ) const {GUCEF_TRACE; return m_datablock;}

    const GUCEF::ANIMATION::TSkeletonDefinitionPtr& GetDefinition( void ) const {GUCEF_TRACE; return m_definition;}

    /** Adds the three clips */
    bool AddClips( GUCEF::ANIMPLUGINOGRENEXT::CCrowdClipBaker& baker ) const;

    static const char* GetClipName( GUCEF::UInt32 clip );

    static GUCEF::Float32 GetClipDuration( GUCEF::UInt32 clip );

    /** The part of the picture below which a level is used */
    static GUCEF::Float32 GetScreenShare( GUCEF::UInt32 level );

    static GUCEF::UInt32 GetTriangleCount( const Ogre::MeshPtr& mesh, GUCEF::UInt32 level );

    private:

    CCrowdArticle( const CCrowdArticle& src );              /**< not implemented */
    CCrowdArticle& operator=( const CCrowdArticle& src );   /**< not implemented */

    void MakeSkeleton( const GUCEF::CORE::CString& name );
    Ogre::VertexArrayObject* MakeLevel( GUCEF::UInt32 level );
    void MakeDatablock( const GUCEF::CORE::CString& name );

    private:

    GUCEF::UInt32 m_kind;
    Ogre::Vector3 m_joints[ BoneCount ];
    Ogre::Vector3 m_ends[ BoneCount ];
    GUCEF::ANIMPLUGINOGRENEXT::OgreV1Names::TOgreV1SkeletonPtr m_skeleton;
    GUCEF::ANIMATION::TSkeletonDefinitionPtr m_definition;
    Ogre::MeshPtr m_mesh;
    Ogre::HlmsPbsDatablock* m_datablock;
    Ogre::TextureGpu* m_textures[ 2 ];
};

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMPLUGIN_OGRENEXT_TESTAPP_TESTOGRENEXTCROWDARTICLE_H ? */
