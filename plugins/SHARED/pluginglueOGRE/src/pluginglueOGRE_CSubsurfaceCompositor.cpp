/*
 *  pluginglueOGRE: the screen space subsurface scattering compositor of a viewport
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

#include <string.h>

#include "OgreRoot.h"
#include "OgreMaterialManager.h"
#include "OgreRenderSystem.h"
#include "OgreRenderSystemCapabilities.h"
#include "OgreCompositorManager.h"
#include "OgreCompositor.h"
#include "OgreCompositionTechnique.h"
#include "OgreCompositionTargetPass.h"
#include "OgreCompositionPass.h"
#include "OgreCompositorChain.h"
#include "OgreMaterial.h"
#include "OgreTechnique.h"
#include "OgrePass.h"
#include "OgreCamera.h"
#include "OgreGpuProgramParams.h"
#include "OgreTexture.h"
#include "OgreHardwarePixelBuffer.h"
#include "OgreRenderTexture.h"

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#include "pluginglueOGRE_CSubsurfaceCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSUBSURFACECOMPOSITOR_H ? */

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

const Float32 CSubsurfaceCompositor::KernelRange = 0.99f;

namespace {

const UInt32 KernelFloats = 4 * CSubsurfaceCompositor::KernelSamples;

struct SProfileSlot
{
    CORE::CString resourceName;
    MATERIAL::CSubsurfaceProfile profile;
    Float32 kernel[ KernelFloats ];
};

typedef GUCEF::vector< SProfileSlot > TSlotVector;

/** The slots, and a counter that changes whenever a kernel does */
TSlotVector&
GetSlots( void )
{GUCEF_TRACE;

    static TSlotVector slots;
    return slots;
}

UInt32&
GetRevision( void )
{GUCEF_TRACE;

    static UInt32 revision = 0;
    return revision;
}

/** The kernel of a profile: the Jimenez kernel, for a profile without scattering the weight 1 at offset 0 */
bool
BuildKernel( const MATERIAL::CSubsurfaceProfile& profile, Float32* kernel, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !profile.IsValid( problem ) )
        return false;
    Float32 scales[ 3 ];
    profile.GetBurleyScales( scales );
    const UInt32 samples = CSubsurfaceCompositor::KernelSamples;
    if ( !( scales[ 0 ] > 0.0f ) && !( scales[ 1 ] > 0.0f ) && !( scales[ 2 ] > 0.0f ) )
    {
        for ( UInt32 i=0; i<samples; ++i )
        {
            kernel[ 4 * i + 0 ] = 0 == i ? 1.0f : 0.0f;
            kernel[ 4 * i + 1 ] = 0 == i ? 1.0f : 0.0f;
            kernel[ 4 * i + 2 ] = 0 == i ? 1.0f : 0.0f;
            kernel[ 4 * i + 3 ] = 0.0f;
        }
        return true;
    }
    Float32 offsets[ samples ];
    Float32 weights[ 3 * samples ];
    if ( !profile.BuildSeparableKernel( CSubsurfaceCompositor::KernelTaps, CSubsurfaceCompositor::KernelRange, offsets, weights ) )
    {
        problem = "the subsurface profile " + profile.name + " has no separable kernel";
        return false;
    }
    for ( UInt32 i=0; i<samples; ++i )
    {
        kernel[ 4 * i + 0 ] = weights[ 3 * i + 0 ];
        kernel[ 4 * i + 1 ] = weights[ 3 * i + 1 ];
        kernel[ 4 * i + 2 ] = weights[ 3 * i + 2 ];
        kernel[ 4 * i + 3 ] = offsets[ i ];
    }
    return true;
}

/** The parameters of the fragment program of the pass of a material */
Ogre::GpuProgramParametersSharedPtr
GetFragmentParameters( Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    if ( !material || 0 == material->getNumTechniques() || 0 == material->getTechnique( 0 )->getNumPasses() )
        return Ogre::GpuProgramParametersSharedPtr();
    Ogre::Pass* pass = material->getTechnique( 0 )->getPass( 0 );
    if ( !pass->hasFragmentProgram() )
        return Ogre::GpuProgramParametersSharedPtr();
    Ogre::GpuProgramParametersSharedPtr parameters = pass->getFragmentProgramParameters();
    parameters->setIgnoreMissingParams( true );
    return parameters;
}

const char* const BlurMaterialName = "GucefSubsurface/Blur";
const char* const CompositeMaterialName = "GucefSubsurface/Composite";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CSubsurfaceCompositor::IsSupported( void )
{GUCEF_TRACE;

    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == root || GUCEF_NULL == root->getRenderSystem() )
        return false;
    const Ogre::RenderSystemCapabilities* capabilities = root->getRenderSystem()->getCapabilities();
    if ( GUCEF_NULL == capabilities || !capabilities->hasCapability( Ogre::RSC_TEXTURE_FLOAT ) || capabilities->getNumMultiRenderTargets() < 2 )
        return false;
    Ogre::CompositorManager* compositors = Ogre::CompositorManager::getSingletonPtr();
    return GUCEF_NULL != compositors && Ogre::MaterialManager::getSingleton().resourceExists( BlurMaterialName ) &&
           Ogre::MaterialManager::getSingleton().resourceExists( CompositeMaterialName );
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceCompositor::AcquireProfileSlot( const CORE::CString& resourceName, const MATERIAL::CSubsurfaceProfile& profile, UInt32& slot, CORE::CString& problem )
{GUCEF_TRACE;

    TSlotVector& slots = GetSlots();
    Float32 kernel[ KernelFloats ];
    if ( !BuildKernel( profile, kernel, problem ) )
        return false;
    for ( size_t i=0; i<slots.size(); ++i )
    {
        if ( slots[ i ].resourceName == resourceName )
        {
            if ( !profile.HasSameValues( slots[ i ].profile ) )
            {
                slots[ i ].profile = profile;
                memcpy( slots[ i ].kernel, kernel, sizeof( kernel ) );
                ++GetRevision();
            }
            slot = (UInt32) i;
            return true;
        }
    }
    if ( slots.size() >= ProfileCount )
    {
        problem = "the subsurface pass holds " + CORE::ToString( ProfileCount ) + " subsurface profiles and \"" + resourceName + "\" is another one";
        return false;
    }
    SProfileSlot entry;
    entry.resourceName = resourceName;
    entry.profile = profile;
    memcpy( entry.kernel, kernel, sizeof( kernel ) );
    slots.push_back( entry );
    ++GetRevision();
    slot = (UInt32) ( slots.size() - 1 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceCompositor::GetKernel( UInt32 slot, Float32 kernel[ 4 * KernelSamples ] )
{GUCEF_TRACE;

    const TSlotVector& slots = GetSlots();
    if ( slot >= (UInt32) slots.size() || GUCEF_NULL == kernel )
        return false;
    memcpy( kernel, slots[ slot ].kernel, sizeof( slots[ slot ].kernel ) );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CSubsurfaceCompositor::GetProfileSlotCount( void )
{GUCEF_TRACE;

    return (UInt32) GetSlots().size();
}

/*-------------------------------------------------------------------------*/

namespace {

bool&
GetSplitMaterialsNoted( void )
{
    static bool noted = false;
    return noted;
}

CSubsurfaceCompositor::TRefusedMaterialVector&
GetRefusedMaterialList( void )
{
    static CSubsurfaceCompositor::TRefusedMaterialVector refused;
    return refused;
}

MT::CMutex&
GetRefusedMaterialLock( void )
{
    static MT::CMutex lock;
    return lock;
}

}

void
CSubsurfaceCompositor::ReleaseProfileSlots( void )
{GUCEF_TRACE;

    GetSlots().clear();
    GetSplitMaterialsNoted() = false;
    {
        MT::CScopeMutex lock( GetRefusedMaterialLock() );
        GetRefusedMaterialList().clear();
    }
    ++GetRevision();
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceCompositor::NoteSplitMaterial( void )
{GUCEF_TRACE;

    GetSplitMaterialsNoted() = true;
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceCompositor::HasSplitMaterials( void )
{GUCEF_TRACE;

    return GetSplitMaterialsNoted();
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceCompositor::NoteRefusedMaterial( const CORE::CString& material, const CORE::CString& reason )
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetRefusedMaterialLock() );
    TRefusedMaterialVector& list = GetRefusedMaterialList();
    for ( size_t i=0; i<list.size(); ++i )
    {
        if ( list[ i ].material == material )
        {
            list[ i ].reason = reason;
            return;
        }
    }
    SRefusedMaterial entry;
    entry.material = material;
    entry.reason = reason;
    list.push_back( entry );
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceCompositor::ClearRefusedMaterial( const CORE::CString& material )
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetRefusedMaterialLock() );
    TRefusedMaterialVector& list = GetRefusedMaterialList();
    for ( size_t i=0; i<list.size(); ++i )
    {
        if ( list[ i ].material == material )
        {
            list.erase( list.begin() + i );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceCompositor::GetRefusedMaterials( TRefusedMaterialVector& materials )
{GUCEF_TRACE;

    MT::CScopeMutex lock( GetRefusedMaterialLock() );
    materials = GetRefusedMaterialList();
}

/*-------------------------------------------------------------------------*/

CSubsurfaceCompositor::CSubsurfaceCompositor( void )
    : Ogre::CompositorInstance::Listener()
    , m_viewport( GUCEF_NULL )
    , m_compositorName()
    , m_resourceGroup()
    , m_schemeName()
    , m_instance( GUCEF_NULL )
    , m_isEnabled( true )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CSubsurfaceCompositor::~CSubsurfaceCompositor()
{GUCEF_TRACE;

    Destroy();
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceCompositor::Create( Ogre::Viewport* viewport, const CORE::CString& resourceGroup, const CORE::CString& schemeName, CORE::CString& problem )
{GUCEF_TRACE;

    Destroy();
    if ( GUCEF_NULL == viewport || schemeName.IsNULLOrEmpty() )
    {
        problem = "CSubsurfaceCompositor::Create: a viewport and a material scheme are needed";
        return false;
    }
    if ( !IsSupported() )
    {
        problem = "CSubsurfaceCompositor::Create: the render system has no float textures with two colour outputs or the data of the subsurface pass is not loaded";
        return false;
    }
    Ogre::CompositorManager& compositors = Ogre::CompositorManager::getSingleton();
    try
    {
        static UInt32 counter = 0;
        m_compositorName = "GucefSceneLook/SubsurfaceChain" + CORE::ToString( ++counter );
        m_resourceGroup = resourceGroup;
        Ogre::CompositorPtr compositor = compositors.create( m_compositorName, resourceGroup );
        Ogre::CompositionTechnique* technique = compositor->createTechnique();

        // the scene as it is drawn, the two outputs of the subsurface pass on the same depth buffer, the two blur results
        Ogre::CompositionTechnique::TextureDefinition* scene = technique->createTextureDefinition( "scene" );
        scene->width = 0;
        scene->height = 0;
        scene->formatList.push_back( Ogre::PF_FLOAT16_RGBA );
        Ogre::CompositionTechnique::TextureDefinition* buffer = technique->createTextureDefinition( "buffer" );
        buffer->width = 0;
        buffer->height = 0;
        buffer->formatList.push_back( Ogre::PF_FLOAT32_RGBA );
        buffer->formatList.push_back( Ogre::PF_FLOAT32_RGBA );
        Ogre::CompositionTechnique::TextureDefinition* blurHorizontal = technique->createTextureDefinition( "blurHorizontal" );
        blurHorizontal->width = 0;
        blurHorizontal->height = 0;
        blurHorizontal->formatList.push_back( Ogre::PF_FLOAT32_RGBA );
        Ogre::CompositionTechnique::TextureDefinition* blurVertical = technique->createTextureDefinition( "blurVertical" );
        blurVertical->width = 0;
        blurVertical->height = 0;
        blurVertical->formatList.push_back( Ogre::PF_FLOAT32_RGBA );

        Ogre::CompositionTargetPass* target = technique->createTargetPass();
        target->setOutputName( "scene" );
        target->setInputMode( Ogre::CompositionTargetPass::IM_PREVIOUS );

        target = technique->createTargetPass();
        target->setOutputName( "buffer" );
        target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
        target->setMaterialScheme( schemeName );
        // the shadow maps of the frame are made by the draw of the scene above: this draw is of the same camera and lights and reads them
        target->setShadowsEnabled( false );
        Ogre::CompositionPass* pass = target->createPass( Ogre::CompositionPass::PT_CLEAR );
        pass->setClearBuffers( Ogre::FBT_COLOUR );
        pass->setClearColour( Ogre::ColourValue( 0.0f, 0.0f, 0.0f, 0.0f ) );
        target->createPass( Ogre::CompositionPass::PT_RENDERSCENE );

        target = technique->createTargetPass();
        target->setOutputName( "blurHorizontal" );
        target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
        pass = target->createPass( Ogre::CompositionPass::PT_RENDERQUAD );
        pass->setMaterialName( BlurMaterialName );
        pass->setIdentifier( PassBlurHorizontal );
        pass->setInput( 0, "buffer", 0 );
        pass->setInput( 1, "buffer", 0 );
        pass->setInput( 2, "buffer", 1 );

        target = technique->createTargetPass();
        target->setOutputName( "blurVertical" );
        target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
        pass = target->createPass( Ogre::CompositionPass::PT_RENDERQUAD );
        pass->setMaterialName( BlurMaterialName );
        pass->setIdentifier( PassBlurVertical );
        pass->setInput( 0, "blurHorizontal", 0 );
        pass->setInput( 1, "buffer", 0 );
        pass->setInput( 2, "buffer", 1 );

        target = technique->getOutputTargetPass();
        target->setInputMode( Ogre::CompositionTargetPass::IM_NONE );
        pass = target->createPass( Ogre::CompositionPass::PT_RENDERQUAD );
        pass->setMaterialName( CompositeMaterialName );
        pass->setIdentifier( PassComposite );
        pass->setInput( 0, "scene", 0 );
        pass->setInput( 1, "blurVertical", 0 );
        pass->setInput( 2, "buffer", 1 );

        m_viewport = viewport;
        m_schemeName = schemeName;
        m_instance = compositors.addCompositor( viewport, m_compositorName, 0 );
        if ( GUCEF_NULL == m_instance || GUCEF_NULL == m_instance->getTechnique() )
        {
            problem = "CSubsurfaceCompositor::Create: the render system does not support the targets of the subsurface pass";
            Destroy();
            return false;
        }
        m_instance->addListener( this );
        m_instance->setEnabled( m_isEnabled && HasSplitMaterials() );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        problem = "CSubsurfaceCompositor::Create: " + CORE::CString( e.getFullDescription() );
    }
    Destroy();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceCompositor::Destroy( void )
{GUCEF_TRACE;

    Ogre::CompositorManager* compositors = Ogre::CompositorManager::getSingletonPtr();
    if ( GUCEF_NULL != m_instance )
        m_instance->removeListener( this );
    m_instance = GUCEF_NULL;
    if ( GUCEF_NULL != compositors && !m_compositorName.IsNULLOrEmpty() )
    {
        try
        {
            if ( GUCEF_NULL != m_viewport && compositors->hasCompositorChain( m_viewport ) )
            {
                Ogre::CompositorChain* chain = compositors->getCompositorChain( m_viewport );
                const size_t position = chain->getCompositorPosition( m_compositorName.STL_String() );
                if ( Ogre::CompositorChain::NPOS != position )
                    chain->removeCompositor( position );
            }
            compositors->remove( m_compositorName.STL_String(), m_resourceGroup.STL_String() );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSubsurfaceCompositor: the compositor " << m_compositorName << " is not removed: " << e.getFullDescription() );
        }
    }
    m_compositorName.Clear();
    m_resourceGroup.Clear();
    m_schemeName.Clear();
    m_viewport = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceCompositor::IsCreated( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_instance;
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceCompositor::SetEnabled( bool enabled )
{GUCEF_TRACE;

    m_isEnabled = enabled;
    Update();
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceCompositor::Update( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_instance )
        return;
    const bool running = m_isEnabled && HasSplitMaterials();
    if ( m_instance->getEnabled() != running )
        m_instance->setEnabled( running );
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceCompositor::IsRunning( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_instance && m_instance->getEnabled();
}

/*-------------------------------------------------------------------------*/

bool
CSubsurfaceCompositor::IsEnabled( void ) const
{GUCEF_TRACE;

    return m_isEnabled;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CSubsurfaceCompositor::GetSchemeName( void ) const
{GUCEF_TRACE;

    return m_schemeName;
}

/*-------------------------------------------------------------------------*/

Ogre::RenderTarget*
CSubsurfaceCompositor::GetSceneTarget( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_instance )
        return GUCEF_NULL;
    Ogre::TexturePtr texture = m_instance->getTextureInstance( "scene", 0 );
    return texture ? texture->getBuffer()->getRenderTarget() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::RenderTarget*
CSubsurfaceCompositor::GetBufferTarget( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_instance )
        return GUCEF_NULL;
    Ogre::TexturePtr texture = m_instance->getTextureInstance( "buffer", 0 );
    return texture ? texture->getBuffer()->getRenderTarget() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

Ogre::CompositorInstance*
CSubsurfaceCompositor::GetInstance( void ) const
{GUCEF_TRACE;

    return m_instance;
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceCompositor::notifyMaterialSetup( Ogre::uint32 passId, Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    // GLSL before 4.2 has no binding of a sampler in the source: the units are set as constants
    Ogre::GpuProgramParametersSharedPtr parameters = GetFragmentParameters( material );
    if ( !parameters )
        return;
    try
    {
        if ( PassComposite == passId )
        {
            parameters->setNamedConstant( "sceneTex", (int) 0 );
            parameters->setNamedConstant( "diffuseTex", (int) 1 );
            parameters->setNamedConstant( "specularTex", (int) 2 );
        }
        else
        {
            parameters->setNamedConstant( "colourTex", (int) 0 );
            parameters->setNamedConstant( "depthTex", (int) 1 );
            parameters->setNamedConstant( "coverTex", (int) 2 );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSubsurfaceCompositor: The texture units of the pass " << passId << " cannot be set: " << e.getDescription() );
    }
}

/*-------------------------------------------------------------------------*/

void
CSubsurfaceCompositor::notifyMaterialRender( Ogre::uint32 passId, Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    if ( PassBlurHorizontal != passId && PassBlurVertical != passId )
        return;
    Ogre::GpuProgramParametersSharedPtr parameters = GetFragmentParameters( material );
    if ( !parameters || GUCEF_NULL == m_viewport || GUCEF_NULL == m_viewport->getCamera() )
        return;

    // the kernels of every slot, as the shader reads them: ProfileCount x KernelSamples float4
    const TSlotVector& slots = GetSlots();
    GUCEF::vector< Float32 > values( (size_t) ProfileCount * KernelFloats, 0.0f );
    for ( size_t i=0; i<slots.size(); ++i )
        memcpy( &values[ i * KernelFloats ], slots[ i ].kernel, sizeof( slots[ i ].kernel ) );

    const Ogre::Matrix4 projection = m_viewport->getCamera()->getProjectionMatrix();
    try
    {
        const bool horizontal = PassBlurHorizontal == passId;
        parameters->setNamedConstant( "direction", Ogre::Vector4( horizontal ? 1.0f : 0.0f, horizontal ? 0.0f : 1.0f, 0.0f, 0.0f ) );
        parameters->setNamedConstant( "projection", Ogre::Vector4( projection[ 0 ][ 0 ] * 0.5f, projection[ 1 ][ 1 ] * 0.5f, projection[ 3 ][ 2 ], projection[ 3 ][ 3 ] ) );
        parameters->setNamedConstant( "kernel", &values[ 0 ], (size_t) ProfileCount * KernelSamples, 4 );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CSubsurfaceCompositor: The parameters of the blur pass cannot be set: " << e.getDescription() );
    }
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
