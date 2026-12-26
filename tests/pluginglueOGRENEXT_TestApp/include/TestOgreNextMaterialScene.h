/*
 *  pluginglueOGRENEXT_TestApp: Test application for the OgreNext glue modules (pluginglueOGRENEXT)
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

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTMATERIALSCENE_H
#define GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTMATERIALSCENE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreHlms.h"
#include "OgreImage2.h"

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#include "pluginglueOGRENEXT_COgreNextHlmsPbs.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTHLMSPBS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#include "pluginglueOGRENEXT_COgreNextSceneLook.h"
#define GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H
#endif /* GUCEF_PLUGINGLUE_OGRENEXT_COGRENEXTSCENELOOK_H ? */

#include "TestOgreNextEffects.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The PBS of GUCEF with access to what it has compiled */
class CMaterialTestPbs : public GUCEF::PLUGINGLUE::OGRENEXT::COgreNextHlmsPbs
{
    public:

    typedef GUCEF::vector< GUCEF::CORE::CString >  TTextVector;

    CMaterialTestPbs( Ogre::Archive* dataFolder, Ogre::ArchiveVec* libraryFolders );

    virtual ~CMaterialTestPbs();

    /** The number of vertex and pixel shader pairs that were made */
    GUCEF::UInt32 GetShaderCount( void ) const;

    /** The text of all vertex and pixel shaders, in the order in which they were made */
    void GetTexts( TTextVector& texts ) const;

    /** Makes the shaders that there are again in another language ("hlsl" or "metal") and gives their text. No program is compiled.
     *  The HLMS cannot draw afterwards */
    void MakeTextsOfLanguage( const GUCEF::CORE::CString& language, TTextVector& texts );

    /** The shaders that there are have 'expected' in the other languages too, and no command of the HLMS is left in them. Uses MakeTextsOfLanguage() */
    bool IsInOtherLanguages( const char* expected );

    /** Replaces the registered PBS by one of this class, with the library of GUCEF or without it. Not when there are datablocks in use */
    static CMaterialTestPbs* Register( bool withLibrary );

    private:

    CMaterialTestPbs( const CMaterialTestPbs& src );              /**< not implemented */
    CMaterialTestPbs& operator=( const CMaterialTestPbs& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------*/

/**
 *  A scene that is drawn to a texture: a camera at ( 0, 0, 6 ) that looks at the origin, with 45 degrees and a black background.
 *  The middle row of the picture spans x from about -2.5 to 2.5 at z = 0.
 */
class CMaterialTestScene
{
    public:

    static const GUCEF::UInt32 PictureSize = 128;

    /** With shadows there is one map for one directional light. 'workspace' is the definition to use instead of the usual one, 'size' the pixels of a side of the picture */
    CMaterialTestScene( bool withShadows, const char* workspace = GUCEF_NULL, GUCEF::UInt32 size = PictureSize );

    ~CMaterialTestScene();

    /** A unit plane that faces the camera */
    Ogre::Item* AddItem( const char* datablock, const Ogre::Vector3& position, Ogre::Real size );

    /** The same plane as an object of the v1 geometry */
    Ogre::v1::Entity* AddEntity( const char* datablock, const Ogre::Vector3& position, Ogre::Real size );

    Ogre::Light* AddLight( Ogre::uint32 type, const Ogre::Vector3& position, const Ogre::Vector3& direction, Ogre::Real power );

    void Draw( void );

    /** A pixel at the place of a point of the plane z = 0 */
    GUCEF::Int32 Byte( Ogre::Real x, Ogre::Real y, GUCEF::UInt32 channel ) const;

    /** Whether the pixel at a point of the plane z = 0 has a colour; the log says what it has when not */
    bool Is( Ogre::Real x, Ogre::Real y, GUCEF::Int32 r, GUCEF::Int32 g, GUCEF::Int32 b, GUCEF::Int32 tolerance = 3 ) const;

    Ogre::SceneManager* GetSceneManager( void ) const;

    Ogre::Camera* GetCamera( void ) const;

    /** The picture of the last Draw() */
    const Ogre::Image2& GetPicture( void ) const;

    private:

    CMaterialTestScene( const CMaterialTestScene& src );              /**< not implemented */
    CMaterialTestScene& operator=( const CMaterialTestScene& src );   /**< not implemented */

    CEffectTestRig m_rig;
    Ogre::Camera* m_camera;
    Ogre::TextureGpu* m_texture;
    Ogre::CompositorWorkspace* m_workspace;
    GUCEF::UInt32 m_size;
    Ogre::Image2 m_image;
};

/*-------------------------------------------------------------------------*/

/** A scene with a look (COgreNextSceneLook) on a target of its own; the camera sees x and y from -2.4 to 2.4 at z = 0 */
class CLookTestScene
{
    public:

    CLookTestScene( bool sRgbTarget = false, GUCEF::UInt32 size = CMaterialTestScene::PictureSize );

    ~CLookTestScene();

    /** The look has the textures of 'resourceGroup' */
    bool Create( const GUCEF::MATERIAL::CSceneLookDefinition& definition, const char* resourceGroup = "General" );

    /** A square that shines with a colour and reflects nothing */
    Ogre::Item* AddLamp( const Ogre::Vector3& colour, Ogre::Real x, Ogre::Real y, Ogre::Real size );

    void Draw( GUCEF::Float32 deltaSeconds = 0.0f );

    GUCEF::Int32 Byte( Ogre::Real x, Ogre::Real y, GUCEF::UInt32 channel ) const;

    /** Whether a place has a colour of the display that is encoded in sRGB */
    bool Shows( Ogre::Real x, Ogre::Real y, const GUCEF::Float32 display[ 3 ], GUCEF::Int32 tolerance ) const;

    /** Whether a place has a linear colour of the display in sRGB */
    bool Is( Ogre::Real x, Ogre::Real y, const GUCEF::Float32 colour[ 3 ], GUCEF::Int32 tolerance ) const;

    /** The direction in the world from the camera through the middle of the pixel of a place */
    Ogre::Vector3 GetRay( Ogre::Real x, Ogre::Real y ) const;

    /** The picture of the last Draw() */
    const Ogre::Image2& GetPicture( void ) const;

    CMaterialTestScene scene;
    GUCEF::PLUGINGLUE::OGRENEXT::COgreNextSceneLook look;

    private:

    CLookTestScene( const CLookTestScene& src );              /**< not implemented */
    CLookTestScene& operator=( const CLookTestScene& src );   /**< not implemented */

    Ogre::TextureGpu* m_target;
    GUCEF::UInt32 m_size;
    Ogre::Image2 m_image;
};

/*-------------------------------------------------------------------------*/

/** A resource group with files that the tests write */
class CContentGroup
{
    public:

    CContentGroup( void );

    ~CContentGroup();

    static const char* GetName( void );

    /** A page of size x size texels in a float format: 'first' in the texel 0,0 with 'perColumn' and 'perRow' on top of it for each column and row */
    void AddPage( const char* name, GUCEF::UInt32 size, const Ogre::ColourValue& first, const Ogre::ColourValue& perColumn = Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ),
                  const Ogre::ColourValue& perRow = Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ), Ogre::PixelFormatGpu format = Ogre::PFG_RGBA16_FLOAT ) const;

    /** A cube with one colour for each face, in the order +X, -X, +Y, -Y, +Z, -Z */
    void AddCube( const char* name, const Ogre::ColourValue faces[ 6 ] ) const;

    void AddText( const char* name, const GUCEF::CORE::CString& text ) const;

    void AddFile( const char* name, const GUCEF::CORE::CDynamicBuffer& content ) const;

    private:

    /** The archive lists its files when it is loaded, the group when the location is added */
    void Refresh( void ) const;

    CContentGroup( const CContentGroup& src );              /**< not implemented */
    CContentGroup& operator=( const CContentGroup& src );   /**< not implemented */

    GUCEF::CORE::CString m_dir;
};

/*-------------------------------------------------------------------------*/

/** A datablock of the PBS with a diffuse colour and a roughness of 1 */
Ogre::HlmsPbsDatablock*
MakeMaterialTestDatablock( const char* name, const Ogre::Vector3& diffuse );

/** The definition of a shadow node with one map for one directional light */
void
MakeMaterialTestShadowNode( const char* name );

/** A small texture array with one slice of one colour in RGBA8 */
Ogre::TextureGpu*
MakeMaterialTestTexture( const char* name, GUCEF::UInt8 r, GUCEF::UInt8 g, GUCEF::UInt8 b, GUCEF::UInt8 a );

/** Writes a picture as a .ppm to the directory that the environment variable GUCEF_TEST_PICTURES names, for a look at it. Nothing without the variable */
void
SaveMaterialTestPicture( const GUCEF::CORE::CString& name, const Ogre::Image2& picture );

/** The share of the pixels that differ by more than 'tolerance' in a channel, 1 for pictures of different sizes. 'mean' is the mean difference of the channels */
GUCEF::Float32
CompareMaterialTestPictures( const Ogre::Image2& a, const Ogre::Image2& b, GUCEF::Int32 tolerance, GUCEF::Float32& mean );

/** Runs 'tests' with the OgreNext systems on OpenGL and on Vulkan, each when it can be used on this system */
void
RunOnMaterialTestRenderers( const char* suite, void ( *tests )( const char* renderer ) );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRENEXT_TESTAPP_TESTOGRENEXTMATERIALSCENE_H ? */
