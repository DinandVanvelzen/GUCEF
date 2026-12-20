/*
 *  pluginglueOGRE: The runtime virtual texture of a volume: world height and a clipmap of the terrain surface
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
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <math.h>

#include "OgreComponents.h"
#include "OgreRoot.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreRenderTexture.h"
#include "OgreTextureManager.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgreSceneManager.h"
#include "OgreSceneNode.h"
#include "OgreCamera.h"
#include "OgreViewport.h"
#include "OgreMath.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifdef OGRE_BUILD_COMPONENT_TERRAIN
#ifndef GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#include "pluginglueOGRE_CGupTerrainMaterialGenerator.h"
#define GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CGUPTERRAINMATERIALGENERATOR_H ? */
#endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */

#include "pluginglueOGRE_CRuntimeVirtualTexture.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PLUGINGLUE {
namespace OGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::map< CORE::CString, CRuntimeVirtualTexture* > TVolumeMap;

/** The volumes by name (render thread) */
TVolumeMap&
GetVolumes( void )
{GUCEF_TRACE;

    static TVolumeMap volumes;
    return volumes;
}

/** The share of the level edge of the sample shader that is blended toward the next level */
const Float32 LevelBlendBand = 0.125f;

/** The material whose technique draws nothing: the technique of the scheme for every material without one */
const char* const NoSurfaceMaterialName = "GucefVirtualTexture/NoSurface";

/** The smallest extent of a volume axis used to invert its transform */
const Ogre::Real SmallestExtent = 1e-6f;

void
RemoveTexture( Ogre::TexturePtr& texture )
{GUCEF_TRACE;

    if ( texture && Ogre::TextureManager::getSingletonPtr() )
        Ogre::TextureManager::getSingleton().remove( texture );
    texture.reset();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const Ogre::String&
CRuntimeVirtualTexture::GetSchemeName( void )
{GUCEF_TRACE;

    static const Ogre::String schemeName( "GucefVirtualTexture" );
    return schemeName;
}

/*-------------------------------------------------------------------------*/

CRuntimeVirtualTexture*
CRuntimeVirtualTexture::Find( const CORE::CString& name )
{GUCEF_TRACE;

    TVolumeMap& volumes = GetVolumes();
    TVolumeMap::iterator i = volumes.find( name );
    return i != volumes.end() ? (*i).second : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CRuntimeVirtualTexture::CRuntimeVirtualTexture( const CORE::CString& name )
    : Ogre::MaterialManager::Listener()
    , m_name( name )
    , m_corner( Ogre::Vector3::ZERO )
    , m_orientation( Ogre::Quaternion::IDENTITY )
    , m_size( Ogre::Vector3::UNIT_SCALE )
    , m_worldToVolume( Ogre::Matrix4::IDENTITY )
    , m_volumeToWorld( Ogre::Matrix4::IDENTITY )
    , m_heightTexture()
    , m_heightTransform( 1.0f, 1.0f, 0.0f, 0.0f )
    , m_sceneManager( GUCEF_NULL )
    , m_albedoTexture()
    , m_normalTexture()
    , m_levelAlbedo()
    , m_levelNormal()
    , m_target( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_cameraNode( GUCEF_NULL )
    , m_viewports()
    , m_levelCount( 0 )
    , m_resolution( 0 )
    , m_wantedMipCount( DefaultMipCount )
    , m_mipCount( 0 )
    , m_firstLevelSide( 0.0f )
    , m_levelRectangles()
    , m_levelAtlas()
    , m_levelDirty()
    , m_drawCount( 0 )
{GUCEF_TRACE;

    TVolumeMap& volumes = GetVolumes();
    if ( volumes.find( name ) != volumes.end() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CRuntimeVirtualTexture: There is a volume named \"" << name << "\" already: this one cannot be found by name" );
    }
    else
    {
        volumes[ name ] = this;
    }
}

/*-------------------------------------------------------------------------*/

CRuntimeVirtualTexture::~CRuntimeVirtualTexture()
{GUCEF_TRACE;

    DestroyClipmap();
    RemoveTexture( m_heightTexture );
    TVolumeMap& volumes = GetVolumes();
    TVolumeMap::iterator i = volumes.find( m_name );
    if ( i != volumes.end() && (*i).second == this )
        volumes.erase( i );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRuntimeVirtualTexture::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTexture::SetVolume( const Ogre::Vector3& corner, const Ogre::Quaternion& orientation, const Ogre::Vector3& size )
{GUCEF_TRACE;

    m_corner = corner;
    m_orientation = orientation;
    m_size = size;
    UpdateTransform();
    Invalidate();
}

/*-------------------------------------------------------------------------*/

const Ogre::Vector3&
CRuntimeVirtualTexture::GetCorner( void ) const
{GUCEF_TRACE;

    return m_corner;
}

/*-------------------------------------------------------------------------*/

const Ogre::Quaternion&
CRuntimeVirtualTexture::GetOrientation( void ) const
{GUCEF_TRACE;

    return m_orientation;
}

/*-------------------------------------------------------------------------*/

const Ogre::Vector3&
CRuntimeVirtualTexture::GetSize( void ) const
{GUCEF_TRACE;

    return m_size;
}

/*-------------------------------------------------------------------------*/

const Ogre::Matrix4&
CRuntimeVirtualTexture::GetWorldToVolume( void ) const
{GUCEF_TRACE;

    return m_worldToVolume;
}

/*-------------------------------------------------------------------------*/

const Ogre::Matrix4&
CRuntimeVirtualTexture::GetVolumeToWorld( void ) const
{GUCEF_TRACE;

    return m_volumeToWorld;
}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTexture::UpdateTransform( void )
{GUCEF_TRACE;

    const Ogre::Vector3 extent( std::max( Ogre::Math::Abs( m_size.x ), SmallestExtent ),
                                std::max( Ogre::Math::Abs( m_size.y ), SmallestExtent ),
                                std::max( Ogre::Math::Abs( m_size.z ), SmallestExtent ) );
    m_volumeToWorld.makeTransform( m_corner, extent, m_orientation );
    m_worldToVolume.makeInverseTransform( m_corner, extent, m_orientation );
}

/*-------------------------------------------------------------------------*/

Ogre::Vector3
CRuntimeVirtualTexture::GetVolumeCoordinates( const Ogre::Vector3& world ) const
{GUCEF_TRACE;

    return m_worldToVolume * world;
}

/*-------------------------------------------------------------------------*/

bool
CRuntimeVirtualTexture::SampleTerrainHeight( const CTerrainDefinition& definition   ,
                                             const GUCEF::vector< UInt16 >& samples ,
                                             const Ogre::Vector3& origin            ,
                                             Float32 x                              ,
                                             Float32 z                              ,
                                             Float32& height                        )
{GUCEF_TRACE;

    if ( definition.columns < 1 || definition.rows < 1 || definition.spacing <= 0.0f ||
         samples.size() < (size_t) definition.columns * definition.rows )
        return false;
    const Float32 fx = ( x - (Float32) origin.x ) / definition.spacing;
    const Float32 fz = ( z - (Float32) origin.z ) / definition.spacing;
    const Float32 lastColumn = (Float32) ( definition.columns - 1 );
    const Float32 lastRow = (Float32) ( definition.rows - 1 );
    if ( fx < 0.0f || fz < 0.0f || fx > lastColumn || fz > lastRow )
        return false;
    const UInt32 c0 = std::min( (UInt32) fx, definition.columns - 1 );
    const UInt32 r0 = std::min( (UInt32) fz, definition.rows - 1 );
    const UInt32 c1 = std::min( c0 + 1, definition.columns - 1 );
    const UInt32 r1 = std::min( r0 + 1, definition.rows - 1 );
    const Float32 tx = fx - (Float32) c0;
    const Float32 tz = fz - (Float32) r0;
    const Float32 s00 = (Float32) samples[ (size_t) r0 * definition.columns + c0 ];
    const Float32 s10 = (Float32) samples[ (size_t) r0 * definition.columns + c1 ];
    const Float32 s01 = (Float32) samples[ (size_t) r1 * definition.columns + c0 ];
    const Float32 s11 = (Float32) samples[ (size_t) r1 * definition.columns + c1 ];
    const Float32 sample = Ogre::Math::lerp( Ogre::Math::lerp( s00, s10, tx ), Ogre::Math::lerp( s01, s11, tx ), tz );
    height = definition.heightBias + definition.heightScale * sample;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRuntimeVirtualTexture::ComputeWorldHeight( const CTerrainDefinition& definition   ,
                                            const GUCEF::vector< UInt16 >& samples ,
                                            const Ogre::Vector3& origin            ,
                                            UInt32& columns                        ,
                                            UInt32& rows                           ,
                                            GUCEF::vector< UInt16 >& texels        ) const
{GUCEF_TRACE;

    if ( definition.spacing <= 0.0f )
        return false;
    columns = std::max( (UInt32) 2, (UInt32) ( Ogre::Math::Abs( m_size.x ) / definition.spacing + 0.5f ) + 1 );
    rows = std::max( (UInt32) 2, (UInt32) ( Ogre::Math::Abs( m_size.z ) / definition.spacing + 0.5f ) + 1 );
    texels.assign( (size_t) columns * rows, 0 );
    for ( UInt32 r=0; r<rows; ++r )
    {
        const Ogre::Real v = (Ogre::Real) r / (Ogre::Real) ( rows - 1 );
        for ( UInt32 c=0; c<columns; ++c )
        {
            const Ogre::Real u = (Ogre::Real) c / (Ogre::Real) ( columns - 1 );
            const Ogre::Vector3 world = m_volumeToWorld * Ogre::Vector3( u, 0.0f, v );
            Float32 height = 0.0f;
            if ( !SampleTerrainHeight( definition, samples, origin, (Float32) world.x, (Float32) world.z, height ) )
                continue;
            const Ogre::Real h = Ogre::Math::Clamp( GetVolumeCoordinates( Ogre::Vector3( world.x, height, world.z ) ).y, (Ogre::Real) 0.0f, (Ogre::Real) 1.0f );
            texels[ (size_t) r * columns + c ] = (UInt16) ( h * 65535.0f + 0.5f );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRuntimeVirtualTexture::BuildWorldHeight( const CTerrainDefinition& definition   ,
                                          const GUCEF::vector< UInt16 >& samples ,
                                          const Ogre::Vector3& origin            ,
                                          const CORE::CString& resourceGroup     ,
                                          CORE::CString& problem                 )
{GUCEF_TRACE;

    UInt32 columns = 0;
    UInt32 rows = 0;
    GUCEF::vector< UInt16 > texels;
    if ( !ComputeWorldHeight( definition, samples, origin, columns, rows, texels ) )
    {
        problem = "the terrain has no spacing";
        return false;
    }
    try
    {
        RemoveTexture( m_heightTexture );
        m_heightTexture = Ogre::TextureManager::getSingleton().createManual( "GucefVirtualTexture/" + m_name + "/Height", resourceGroup,
                                                                             Ogre::TEX_TYPE_2D, columns, rows, 0, Ogre::PF_L16,
                                                                             Ogre::TU_STATIC_WRITE_ONLY );
        const Ogre::PixelBox box( columns, rows, 1, Ogre::PF_L16, &texels[ 0 ] );
        m_heightTexture->getBuffer()->blitFromMemory( box );
    }
    catch ( const Ogre::Exception& e )
    {
        RemoveTexture( m_heightTexture );
        problem = "the height texture cannot be made: " + e.getDescription();
        return false;
    }
    m_heightTransform = Ogre::Vector4( (Ogre::Real) ( columns - 1 ) / (Ogre::Real) columns, (Ogre::Real) ( rows - 1 ) / (Ogre::Real) rows,
                                       0.5f / (Ogre::Real) columns, 0.5f / (Ogre::Real) rows );
    return true;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CRuntimeVirtualTexture::GetHeightTexture( void ) const
{GUCEF_TRACE;

    return m_heightTexture;
}

/*-------------------------------------------------------------------------*/

const Ogre::Vector4&
CRuntimeVirtualTexture::GetHeightTextureTransform( void ) const
{GUCEF_TRACE;

    return m_heightTransform;
}

/*-------------------------------------------------------------------------*/

bool
CRuntimeVirtualTexture::IsClipmapSupported( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::RenderSystem* renderSystem = GUCEF_NULL != root ? root->getRenderSystem() : GUCEF_NULL;
    if ( GUCEF_NULL == renderSystem || GUCEF_NULL == renderSystem->getCapabilities() )
        return false;
    return renderSystem->getCapabilities()->getNumMultiRenderTargets() >= 2;
}

/*-------------------------------------------------------------------------*/

bool
CRuntimeVirtualTexture::AreMipmapsSupported( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    Ogre::RenderSystem* renderSystem = GUCEF_NULL != root ? root->getRenderSystem() : GUCEF_NULL;
    // the copy of the Vulkan render system goes through the memory of the program
    return GUCEF_NULL != renderSystem && "Vulkan Rendering Subsystem" != renderSystem->getName();
}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTexture::SetMipCount( UInt32 mipCount )
{GUCEF_TRACE;

    m_wantedMipCount = std::max( (UInt32) 1, std::min( mipCount, (UInt32) MaxMipCount ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CRuntimeVirtualTexture::GetMipCount( void ) const
{GUCEF_TRACE;

    return HasClipmap() ? m_mipCount : m_wantedMipCount;
}

/*-------------------------------------------------------------------------*/

bool
CRuntimeVirtualTexture::CreateClipmap( Ogre::SceneManager& sceneManager           ,
                                       UInt32 levelCount                          ,
                                       UInt32 resolution                          ,
                                       Float32 firstLevelSide                     ,
                                       const CORE::CString& resourceGroup         ,
                                       CORE::CString& problem                     )
{GUCEF_TRACE;

    DestroyClipmap();
    if ( 0 == levelCount || 0 == resolution )
    {
        problem = "a clipmap needs a level and a resolution";
        return false;
    }
    if ( !IsClipmapSupported() )
    {
        problem = "the render system has fewer than 2 multiple render targets";
        return false;
    }
    if ( firstLevelSide <= 0.0f )
        firstLevelSide = std::max( Ogre::Math::Abs( m_size.x ), Ogre::Math::Abs( m_size.z ) ) / (Float32) ( 1u << std::min( levelCount - 1, (UInt32) 31 ) );
    if ( firstLevelSide <= 0.0f )
    {
        problem = "the volume has no horizontal size";
        return false;
    }

    // the levels side by side in one atlas per render target
    const UInt32 atlasColumns = (UInt32) ceil( sqrt( (double) levelCount ) );
    const UInt32 atlasRows = ( levelCount + atlasColumns - 1 ) / atlasColumns;
    const CORE::CString prefix = "GucefVirtualTexture/" + m_name;
    UInt32 mipCount = AreMipmapsSupported() ? m_wantedMipCount : 1;
    while ( mipCount > 1 && ( 0 != resolution % ( 1u << ( mipCount - 1 ) ) || ( resolution >> ( mipCount - 1 ) ) < (UInt32) SmallestMipSide ) )
        --mipCount;
    const bool hasMipmaps = mipCount > 1;
    try
    {
        Ogre::TextureManager& textures = Ogre::TextureManager::getSingleton();
        const int usage = hasMipmaps ? Ogre::TU_DEFAULT : Ogre::TU_RENDERTARGET;
        m_albedoTexture = textures.createManual( prefix + "/Albedo", resourceGroup, Ogre::TEX_TYPE_2D, atlasColumns * resolution,
                                                 atlasRows * resolution, (int) mipCount - 1, Ogre::PF_BYTE_RGBA, usage );
        m_normalTexture = textures.createManual( prefix + "/Normal", resourceGroup, Ogre::TEX_TYPE_2D, atlasColumns * resolution,
                                                 atlasRows * resolution, (int) mipCount - 1, Ogre::PF_BYTE_RGBA, usage );
        if ( hasMipmaps )
        {
            m_levelAlbedo = textures.createManual( prefix + "/LevelAlbedo", resourceGroup, Ogre::TEX_TYPE_2D, resolution, resolution, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
            m_levelNormal = textures.createManual( prefix + "/LevelNormal", resourceGroup, Ogre::TEX_TYPE_2D, resolution, resolution, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
        }
        Ogre::RenderTexture* targets[ 2 ] = { ( hasMipmaps ? m_levelAlbedo : m_albedoTexture )->getBuffer()->getRenderTarget(),
                                              ( hasMipmaps ? m_levelNormal : m_normalTexture )->getBuffer()->getRenderTarget() };
        m_target = Ogre::Root::getSingleton().getRenderSystem()->createMultiRenderTarget( prefix + "/Target" );
        for ( UInt32 t=0; t<2; ++t )
        {
            targets[ t ]->setAutoUpdated( false );
            m_target->bindSurface( t, targets[ t ] );
        }
        m_target->setAutoUpdated( false );

        m_sceneManager = &sceneManager;
        m_camera = sceneManager.createCamera( prefix + "/Camera" );
        m_camera->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
        m_camera->setAutoAspectRatio( false );
        m_camera->setAspectRatio( 1.0f );
        m_cameraNode = sceneManager.getRootSceneNode()->createChildSceneNode();
        m_cameraNode->attachObject( m_camera );

        for ( UInt32 l=0; l<levelCount; ++l )
        {
            const UInt32 column = l % atlasColumns;
            const UInt32 row = l / atlasColumns;
            m_levelAtlas.push_back( Ogre::Vector4( (Ogre::Real) column / (Ogre::Real) atlasColumns, (Ogre::Real) row / (Ogre::Real) atlasRows,
                                                   1.0f / (Ogre::Real) atlasColumns, 1.0f / (Ogre::Real) atlasRows ) );
            // with mipmaps every level is drawn into the same textures
            if ( hasMipmaps && l > 0 )
                continue;
            Ogre::Viewport* viewport = hasMipmaps ? m_target->addViewport( m_camera ) :
                                                    m_target->addViewport( m_camera, (int) l, (Ogre::Real) column / (Ogre::Real) atlasColumns,
                                                                           (Ogre::Real) row / (Ogre::Real) atlasRows, 1.0f / (Ogre::Real) atlasColumns,
                                                                           1.0f / (Ogre::Real) atlasRows );
            viewport->setAutoUpdated( false );
            viewport->setClearEveryFrame( true, Ogre::FBT_COLOUR | Ogre::FBT_DEPTH );
            viewport->setBackgroundColour( Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ) );
            viewport->setMaterialScheme( GetSchemeName() );
            viewport->setOverlaysEnabled( false );
            viewport->setSkiesEnabled( false );
            viewport->setShadowsEnabled( false );
            m_viewports.push_back( viewport );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "the clipmap cannot be made: " + e.getDescription();
        DestroyClipmap();
        return false;
    }

    m_levelCount = levelCount;
    m_resolution = resolution;
    m_mipCount = mipCount;
    m_firstLevelSide = firstLevelSide;
    // no place of the volume is in a level that is not drawn
    m_levelRectangles.assign( levelCount, Ogre::Vector4( -2.0f, -2.0f, 1.0f, 1.0f ) );
    m_levelDirty.assign( levelCount, true );
    m_drawCount = 0;

    // every material without a technique of the scheme draws nothing in it
    Ogre::MaterialManager::getSingleton().addListener( this, GetSchemeName() );
    #ifdef OGRE_BUILD_COMPONENT_TERRAIN
    CGupTerrainMaterialGenerator::AddVirtualTextureUser();
    #endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTexture::DestroyClipmap( void )
{GUCEF_TRACE;

    const bool hadClipmap = 0 < m_levelCount;
    if ( GUCEF_NULL != m_target )
    {
        m_target->removeAllViewports();
        Ogre::Root* root = Ogre::Root::getSingletonPtr();
        if ( GUCEF_NULL != root && GUCEF_NULL != root->getRenderSystem() )
            root->getRenderSystem()->destroyRenderTarget( m_target->getName() );
        m_target = GUCEF_NULL;
    }
    m_viewports.clear();
    if ( GUCEF_NULL != m_sceneManager )
    {
        if ( GUCEF_NULL != m_cameraNode )
            m_sceneManager->destroySceneNode( m_cameraNode );
        if ( GUCEF_NULL != m_camera )
            m_sceneManager->destroyCamera( m_camera );
    }
    m_cameraNode = GUCEF_NULL;
    m_camera = GUCEF_NULL;
    m_sceneManager = GUCEF_NULL;
    RemoveTexture( m_albedoTexture );
    RemoveTexture( m_normalTexture );
    RemoveTexture( m_levelAlbedo );
    RemoveTexture( m_levelNormal );
    m_levelRectangles.clear();
    m_levelAtlas.clear();
    m_levelDirty.clear();
    m_levelCount = 0;
    m_resolution = 0;
    if ( hadClipmap )
    {
        if ( GUCEF_NULL != Ogre::MaterialManager::getSingletonPtr() )
            Ogre::MaterialManager::getSingleton().removeListener( this, GetSchemeName() );
        #ifdef OGRE_BUILD_COMPONENT_TERRAIN
        CGupTerrainMaterialGenerator::RemoveVirtualTextureUser();
        #endif /* OGRE_BUILD_COMPONENT_TERRAIN ? */
    }
}

/*-------------------------------------------------------------------------*/

bool
CRuntimeVirtualTexture::HasClipmap( void ) const
{GUCEF_TRACE;

    return 0 < m_levelCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CRuntimeVirtualTexture::GetLevelCount( void ) const
{GUCEF_TRACE;

    return m_levelCount;
}

/*-------------------------------------------------------------------------*/

UInt32
CRuntimeVirtualTexture::GetResolution( void ) const
{GUCEF_TRACE;

    return m_resolution;
}

/*-------------------------------------------------------------------------*/

Float32
CRuntimeVirtualTexture::GetLevelSide( UInt32 level ) const
{GUCEF_TRACE;

    return m_firstLevelSide * (Float32) ( 1u << std::min( level, (UInt32) 31 ) );
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CRuntimeVirtualTexture::GetAlbedoTexture( void ) const
{GUCEF_TRACE;

    return m_albedoTexture;
}

/*-------------------------------------------------------------------------*/

const Ogre::TexturePtr&
CRuntimeVirtualTexture::GetNormalTexture( void ) const
{GUCEF_TRACE;

    return m_normalTexture;
}

/*-------------------------------------------------------------------------*/

Float32
CRuntimeVirtualTexture::ComputeLevelStart( Float32 camera, Float32 side, Float32 volumeSize, Float32 snap )
{GUCEF_TRACE;

    if ( side >= volumeSize )
        return ( volumeSize - side ) * 0.5f;
    const Float32 centre = snap > 0.0f ? (Float32) floor( camera / snap + 0.5f ) * snap : camera;
    return Ogre::Math::Clamp( centre - side * 0.5f, 0.0f, volumeSize - side );
}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTexture::ComputeLevelRectangle( UInt32 level, const Ogre::Vector3& cameraLocal, Ogre::Vector4& rectangle ) const
{GUCEF_TRACE;

    const Float32 side = GetLevelSide( level );
    const Float32 sizeX = std::max( (Float32) Ogre::Math::Abs( m_size.x ), (Float32) SmallestExtent );
    const Float32 sizeZ = std::max( (Float32) Ogre::Math::Abs( m_size.z ), (Float32) SmallestExtent );
    const Float32 startX = ComputeLevelStart( (Float32) cameraLocal.x, side, sizeX, side / 8.0f );
    const Float32 startZ = ComputeLevelStart( (Float32) cameraLocal.z, side, sizeZ, side / 8.0f );
    rectangle = Ogre::Vector4( startX / sizeX, startZ / sizeZ, sizeX / side, sizeZ / side );
}

/*-------------------------------------------------------------------------*/

UInt32
CRuntimeVirtualTexture::Update( const Ogre::Vector3& camera, UInt32 maxLevels )
{GUCEF_TRACE;

    if ( 0 == m_levelCount || GUCEF_NULL == m_target )
        return 0;
    const Ogre::Vector3 volume = GetVolumeCoordinates( camera );
    const Ogre::Vector3 cameraLocal( volume.x * m_size.x, volume.y * m_size.y, volume.z * m_size.z );
    UInt32 drawn = 0;
    for ( UInt32 l=0; l<m_levelCount; ++l )
    {
        Ogre::Vector4 rectangle;
        ComputeLevelRectangle( l, cameraLocal, rectangle );
        // a level that has to wait keeps its place, for that is the one its texels are for
        if ( ( m_levelDirty[ l ] || rectangle != m_levelRectangles[ l ] ) && drawn < maxLevels )
        {
            m_levelRectangles[ l ] = rectangle;
            DrawLevel( l );
            m_levelDirty[ l ] = false;
            ++drawn;
        }
    }
    return drawn;
}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTexture::DrawLevel( UInt32 level )
{GUCEF_TRACE;

    // an orthographic camera above the level looking down the volume's -y: image right along the volume's x, image down
    // along its z, so the texture coordinate of the level is ( x, z ) of the level
    const Ogre::Vector4& rectangle = m_levelRectangles[ level ];
    const Float32 side = GetLevelSide( level );
    const Ogre::Real sizeY = std::max( Ogre::Math::Abs( m_size.y ), SmallestExtent );
    const Ogre::Real margin = std::max( (Ogre::Real) 1.0f, sizeY * 0.01f );
    const Ogre::Vector3 centre( rectangle.x * m_size.x + side * 0.5f, sizeY + margin, rectangle.y * m_size.z + side * 0.5f );
    m_cameraNode->setPosition( m_corner + m_orientation * centre );
    m_cameraNode->setOrientation( m_orientation * Ogre::Quaternion( Ogre::Vector3::UNIT_X, Ogre::Vector3::NEGATIVE_UNIT_Z, Ogre::Vector3::UNIT_Y ) );
    m_camera->setNearClipDistance( margin * 0.5f );
    m_camera->setFarClipDistance( sizeY + margin * 2.0f );
    m_camera->setOrthoWindow( side, side );

    m_target->_beginUpdate();
    m_target->_updateViewport( m_viewports[ m_mipCount > 1 ? 0 : level ], false );
    m_target->_endUpdate();
    if ( m_mipCount > 1 )
    {
        const UInt32 left = (UInt32) ( m_levelAtlas[ level ].x / m_levelAtlas[ level ].z + 0.5f ) * m_resolution;
        const UInt32 top = (UInt32) ( m_levelAtlas[ level ].y / m_levelAtlas[ level ].w + 0.5f ) * m_resolution;
        const Ogre::Box source( 0, 0, m_resolution, m_resolution );
        const Ogre::Box place( left, top, left + m_resolution, top + m_resolution );
        m_albedoTexture->getBuffer()->blit( m_levelAlbedo->getBuffer(), source, place );
        m_normalTexture->getBuffer()->blit( m_levelNormal->getBuffer(), source, place );
    }
    ++m_drawCount;
}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTexture::Invalidate( void )
{GUCEF_TRACE;

    m_levelDirty.assign( m_levelCount, true );
}

/*-------------------------------------------------------------------------*/

void
CRuntimeVirtualTexture::Invalidate( const Ogre::Vector3& minimum, const Ogre::Vector3& maximum )
{GUCEF_TRACE;

    // the volume coordinates of the 8 corners of the box
    Ogre::Real minU = 0.0f, maxU = 0.0f, minV = 0.0f, maxV = 0.0f;
    for ( UInt32 c=0; c<8; ++c )
    {
        const Ogre::Vector3 corner( ( c & 1 ) ? maximum.x : minimum.x, ( c & 2 ) ? maximum.y : minimum.y, ( c & 4 ) ? maximum.z : minimum.z );
        const Ogre::Vector3 volume = GetVolumeCoordinates( corner );
        minU = 0 == c ? volume.x : std::min( minU, volume.x );
        maxU = 0 == c ? volume.x : std::max( maxU, volume.x );
        minV = 0 == c ? volume.z : std::min( minV, volume.z );
        maxV = 0 == c ? volume.z : std::max( maxV, volume.z );
    }
    for ( UInt32 l=0; l<m_levelCount; ++l )
    {
        const Ogre::Vector4& r = m_levelRectangles[ l ];
        if ( r.z <= 0.0f || r.w <= 0.0f )
        {
            m_levelDirty[ l ] = true;
            continue;
        }
        const Ogre::Real endU = r.x + 1.0f / r.z;
        const Ogre::Real endV = r.y + 1.0f / r.w;
        if ( maxU >= r.x && minU <= endU && maxV >= r.y && minV <= endV )
            m_levelDirty[ l ] = true;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CRuntimeVirtualTexture::GetLevelDrawCount( void ) const
{GUCEF_TRACE;

    return m_drawCount;
}

/*-------------------------------------------------------------------------*/

const CRuntimeVirtualTexture::TVector4Vector&
CRuntimeVirtualTexture::GetLevelRectangles( void ) const
{GUCEF_TRACE;

    return m_levelRectangles;
}

/*-------------------------------------------------------------------------*/

const CRuntimeVirtualTexture::TVector4Vector&
CRuntimeVirtualTexture::GetLevelAtlas( void ) const
{GUCEF_TRACE;

    return m_levelAtlas;
}

/*-------------------------------------------------------------------------*/

Ogre::Vector4
CRuntimeVirtualTexture::GetSampleParameters( void ) const
{GUCEF_TRACE;

    const Ogre::Real resolution = (Ogre::Real) std::max( m_resolution, (UInt32) 1 );
    return Ogre::Vector4( 2.0f / resolution, LevelBlendBand, 0.5f / resolution, (Ogre::Real) ( std::max( m_mipCount, (UInt32) 1 ) - 1 ) );
}

/*-------------------------------------------------------------------------*/

UInt32
CRuntimeVirtualTexture::SelectLevel( const Ogre::Vector4* rectangles, UInt32 count, Float32 u, Float32 v, Float32 edge, Float32 band, Float32& blend, Float32 footprint, UInt32 smallestMip )
{GUCEF_TRACE;

    blend = 0.0f;
    if ( GUCEF_NULL == rectangles )
        return count;
    for ( UInt32 l=0; l<count; ++l )
    {
        const Float32 x = ( u - (Float32) rectangles[ l ].x ) * (Float32) rectangles[ l ].z;
        const Float32 y = ( v - (Float32) rectangles[ l ].y ) * (Float32) rectangles[ l ].w;
        const Float32 e = std::max( Ogre::Math::Abs( x - 0.5f ), Ogre::Math::Abs( y - 0.5f ) ) * 2.0f;
        // the last level reaches the border of the volume: the sample is kept inside it
        const bool last = l + 1 == count;
        const Float32 border = smallestMip > 0 ? edge * std::max( footprint, 1.0f ) : edge;
        const bool reaches = 0 == smallestMip || footprint <= (Float32) ( 1u << smallestMip );
        if ( last ? e <= 1.0f : e <= 1.0f - border && reaches )
        {
            if ( !last && band > 0.0f )
                blend = Ogre::Math::Clamp( ( e - ( 1.0f - border - band ) ) / band, 0.0f, 1.0f );
            return l;
        }
        footprint *= 0.5f;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

Ogre::Technique*
CRuntimeVirtualTexture::handleSchemeNotFound( unsigned short /*schemeIndex*/          ,
                                              const Ogre::String& schemeName          ,
                                              Ogre::Material* /*originalMaterial*/    ,
                                              unsigned short /*lodIndex*/             ,
                                              const Ogre::Renderable* /*renderable*/  )
{GUCEF_TRACE;

    if ( schemeName != GetSchemeName() )
        return GUCEF_NULL;
    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    Ogre::MaterialPtr nothing = materials.getByName( NoSurfaceMaterialName, Ogre::RGN_INTERNAL );
    if ( !nothing )
    {
        nothing = materials.create( NoSurfaceMaterialName, Ogre::RGN_INTERNAL );
        nothing->removeAllTechniques();
        nothing->createTechnique()->setSchemeName( GetSchemeName() );
    }
    return nothing->getNumTechniques() > 0 ? nothing->getTechnique( 0 ) : GUCEF_NULL;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
