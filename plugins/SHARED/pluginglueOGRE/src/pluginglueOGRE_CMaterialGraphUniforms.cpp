/*
 *  pluginglueOGRE: the uniforms of a material graph in a program of the run time shader system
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

#include "OgreSubEntity.h"
#include "OgreEntity.h"
#include "OgreMesh.h"
#include "OgreRenderable.h"
#include "OgreMaterialManager.h"
#include "OgreTechnique.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#include "pluginglueOGRE_CMaterialGraphLibrary.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHLIBRARY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#include "pluginglueOGRE_CMaterialGraphSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#include "pluginglueOGRE_CHeightFogSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHEIGHTFOGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSCENETEXTURECOMPOSITOR_H
#include "pluginglueOGRE_CSceneTextureCompositor.h"
#define GUCEF_PLUGINGLUE_OGRE_CSCENETEXTURECOMPOSITOR_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSCENETEXTURECOMPOSITOR_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#include "pluginglueOGRE_CTransformSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CTRANSFORMSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#include "pluginglueOGRE_CMaterialGraphUniforms.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H ? */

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

/** The "default" values of a parameter or collection entry of a graph, up to four */
void
ReadDefault( const CORE::CDataNode& entry, Float32 value[ 4 ] )
{GUCEF_TRACE;

    CORE::CDataNode::TVariantVector defaults;
    if ( entry.GetValuesOfChildByName( "default", defaults ) )
        for ( size_t k=0; k<defaults.size() && k<4; ++k )
            value[ k ] = defaults[ k ].AsFloat32( 0.0f );
}

/*-------------------------------------------------------------------------*/

typedef CMaterialGraphUniforms::TGraphParameterMap TParameterMap;
typedef Ogre::SharedPtr< TParameterMap > TParameterMapPtr;

const char* const SetParametersKey = "gucef.graphParameters";

/** The values that SetMaterialParameter() gave the material, NULL without any */
TParameterMap*
GetSetParameters( const Ogre::Material* material )
{GUCEF_TRACE;

    if ( GUCEF_NULL == material || 0 == material->getNumTechniques() )
        return GUCEF_NULL;
    const TParameterMapPtr* parameters = Ogre::any_cast< TParameterMapPtr >( &material->getTechnique( 0 )->getUserObjectBindings().getUserAny( SetParametersKey ) );
    return GUCEF_NULL != parameters ? parameters->get() : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** Takes the value of a parameter from the list; one value is that of all components */
bool
ReadGiven( const TParameterMap& parameters, const Ogre::String& name, Float32 value[ 4 ] )
{GUCEF_TRACE;

    const TParameterMap::const_iterator given = parameters.find( name );
    if ( given == parameters.end() )
        return false;
    const CMaterialGraphUniforms::TFloatVector& values = (*given).second;
    for ( size_t k=0; k<4; ++k )
        value[ k ] = 1 == values.size() ? values[ 0 ] : ( k < values.size() ? values[ k ] : 0.0f );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The default of a parameter in a graph of a pass. False without the graph or the parameter */
bool
ReadDefaultOfGraph( const Ogre::String& graphName, const Ogre::Material& material, const CORE::CString& parameter, Float32 value[ 4 ] )
{GUCEF_TRACE;

    CORE::CString problem;
    const MATERIAL::CMaterialGraph* graph = graphName.empty() ? GUCEF_NULL : COgreGlobal::Instance()->GetMaterialGraphLibrary().Get( graphName, problem, material.getGroup() );
    if ( GUCEF_NULL == graph )
        return false;
    for ( const CORE::CDataNode* p = graph->parameters.GetFirstChild(); GUCEF_NULL != p; p = p->GetNext() )
    {
        if ( parameter != p->GetAttributeValueOrChildValueByName( "name" ).AsString() )
            continue;
        for ( UInt32 k=0; k<4; ++k )
            value[ k ] = 0.0f;
        ReadDefault( *p, value );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** The value that the script of the material or the default of its graphs gives a parameter */
bool
ReadParameterOfScript( const Ogre::Material& material, const CORE::CString& parameter, Float32 value[ 4 ] )
{GUCEF_TRACE;

    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    const Ogre::String& scheme = Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME;
    if ( GUCEF_NULL == generator || !generator->hasRenderState( scheme ) || 0 == material.getNumTechniques() )
        return false;
    // the stages can name graphs of their own: the script can give the value to one of them alone
    bool hasDefault = false;
    for ( unsigned short pass=0; pass<material.getTechnique( 0 )->getNumPasses(); ++pass )
    {
        const Ogre::RTShader::RenderState* renderState = generator->getRenderState( scheme, material.getName(), material.getGroup(), pass );
        if ( GUCEF_NULL == renderState )
            continue;
        const Ogre::RTShader::SubRenderStateList& states = renderState->getSubRenderStates();
        for ( size_t i=0; i<states.size(); ++i )
        {
            const CMaterialGraphSubRenderState* pixelStage = dynamic_cast< const CMaterialGraphSubRenderState* >( states[ i ] );
            const CTransformSubRenderState* vertexStage = dynamic_cast< const CTransformSubRenderState* >( states[ i ] );
            if ( GUCEF_NULL == pixelStage && GUCEF_NULL == vertexStage )
                continue;
            Float32 defaults[ 4 ];
            if ( !ReadDefaultOfGraph( GUCEF_NULL != pixelStage ? pixelStage->GetGraph() : vertexStage->GetGraph(), material, parameter, defaults ) )
                continue;
            if ( ReadGiven( GUCEF_NULL != pixelStage ? pixelStage->GetGraphParameters() : vertexStage->GetGraphParameters(), parameter.STL_String(), value ) )
                return true;
            for ( UInt32 k=0; k<4 && !hasDefault; ++k )
                value[ k ] = defaults[ k ];
            hasDefault = true;
        }
    }
    return hasDefault;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMaterialGraphUniforms::CMaterialGraphUniforms( void )
    : m_parameterUniforms()
    , m_collectionUniforms()
    , m_timeUniform()
    , m_exposureUniform()
    , m_sunUniform()
    , m_sunIlluminanceUniform()
    , m_sceneOcclusionUniform()
    , m_dynamicUniforms()
    , m_boundsUniform()
    , m_sizeUniform()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphUniforms::CMaterialGraphUniforms( const CMaterialGraphUniforms& src )
    : m_parameterUniforms()
    , m_collectionUniforms()
    , m_timeUniform()
    , m_exposureUniform()
    , m_sunUniform()
    , m_sunIlluminanceUniform()
    , m_sceneOcclusionUniform()
    , m_dynamicUniforms()
    , m_boundsUniform()
    , m_sizeUniform()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphUniforms::~CMaterialGraphUniforms()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphUniforms&
CMaterialGraphUniforms::operator=( const CMaterialGraphUniforms& src )
{GUCEF_TRACE;

    if ( &src != this )
        Clear();
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphUniforms::Clear( void )
{GUCEF_TRACE;

    m_parameterUniforms.clear();
    m_collectionUniforms.clear();
    m_timeUniform.reset();
    m_exposureUniform.reset();
    m_sunUniform.reset();
    m_sunIlluminanceUniform.reset();
    m_sceneOcclusionUniform.reset();
    m_dynamicUniforms.clear();
    m_boundsUniform.reset();
    m_sizeUniform.reset();
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphUniforms::ResolveBounds( Ogre::RTShader::Program& program                    ,
                                       Ogre::RTShader::UniformParameterPtr& bounds         ,
                                       Ogre::RTShader::UniformParameterPtr& size           )
{GUCEF_TRACE;

    if ( !m_boundsUniform )
        m_boundsUniform = program.resolveParameter( Ogre::GCT_FLOAT4, -1, (Ogre::uint16) Ogre::GPV_PER_OBJECT, "gucefMgObjectBounds" );
    if ( !m_sizeUniform )
        m_sizeUniform = program.resolveParameter( Ogre::GCT_FLOAT4, -1, (Ogre::uint16) Ogre::GPV_PER_OBJECT, "gucefMgObjectSize" );
    bounds = m_boundsUniform;
    size = m_sizeUniform;
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphUniforms::Resolve( const MATERIAL::CMaterialGraph& graph, Ogre::RTShader::Program& program, const Ogre::String& uniformPrefix )
{GUCEF_TRACE;

    m_parameterUniforms.clear();
    m_collectionUniforms.clear();
    UInt32 index = 0;
    for ( const CORE::CDataNode* p = graph.parameters.GetFirstChild(); GUCEF_NULL != p; p = p->GetNext(), ++index )
        m_parameterUniforms.push_back( program.getParameterByName( uniformPrefix + CMaterialGraphCompiler::GetParameterUniformName( index ) ) );
    index = 0;
    for ( const CORE::CDataNode* c = graph.collections.GetFirstChild(); GUCEF_NULL != c; c = c->GetNext(), ++index )
        m_collectionUniforms.push_back( program.getParameterByName( uniformPrefix + CMaterialGraphCompiler::GetCollectionUniformName( index ) ) );
    m_timeUniform = program.getParameterByName( CMaterialGraphCompiler::GetTimeUniformName() );
    m_exposureUniform = program.getParameterByName( CMaterialGraphCompiler::GetExposureUniformName() );
    m_sunUniform = program.getParameterByName( CMaterialGraphCompiler::GetSunUniformName() );
    m_sunIlluminanceUniform = program.getParameterByName( CMaterialGraphCompiler::GetSunIlluminanceUniformName() );
    m_sceneOcclusionUniform = program.getParameterByName( CMaterialGraphCompiler::GetSceneOcclusionUniformName() );
    m_dynamicUniforms.clear();
    for ( UInt32 group=0; group<CMaterialGraphCompiler::DynamicParameterCount; ++group )
        m_dynamicUniforms.push_back( program.getParameterByName( CMaterialGraphCompiler::GetDynamicParameterUniformName( group ) ) );
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphUniforms::Update( const MATERIAL::CMaterialGraph& graph, const TGraphParameterMap& givenParameters, const Ogre::Renderable* rend, Float32 exposure ) const
{GUCEF_TRACE;

    // the parameters: the default of the graph, the value the material gives, or the one that was set
    const TParameterMap* setParameters = GetSetParameters( GUCEF_NULL != rend ? rend->getMaterial().get() : GUCEF_NULL );
    size_t index = 0;
    for ( const CORE::CDataNode* p = graph.parameters.GetFirstChild(); GUCEF_NULL != p && index < m_parameterUniforms.size(); p = p->GetNext(), ++index )
    {
        if ( !m_parameterUniforms[ index ] )
            continue;
        Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        ReadDefault( *p, value );
        const Ogre::String name = p->GetAttributeValueOrChildValueByName( "name" ).AsString().STL_String();
        if ( GUCEF_NULL == setParameters || !ReadGiven( *setParameters, name, value ) )
            ReadGiven( givenParameters, name, value );
        m_parameterUniforms[ index ]->setGpuParameter( Ogre::Vector4( value[ 0 ], value[ 1 ], value[ 2 ], value[ 3 ] ) );
    }

    // the collection entries: the value of the registry, else the default of the entry
    CMaterialParameterCollectionRegistry& registry = COgreGlobal::Instance()->GetMaterialParameterCollectionRegistry();
    index = 0;
    for ( const CORE::CDataNode* c = graph.collections.GetFirstChild(); GUCEF_NULL != c && index < m_collectionUniforms.size(); c = c->GetNext(), ++index )
    {
        if ( !m_collectionUniforms[ index ] )
            continue;
        Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        if ( !registry.GetValue( c->GetAttributeValueOrChildValueByName( "collection" ).AsString(), c->GetAttributeValueOrChildValueByName( "parameter" ).AsString(), value ) )
            ReadDefault( *c, value );
        m_collectionUniforms[ index ]->setGpuParameter( Ogre::Vector4( value[ 0 ], value[ 1 ], value[ 2 ], value[ 3 ] ) );
    }

    if ( m_timeUniform )
        m_timeUniform->setGpuParameter( Ogre::Vector4( (Ogre::Real) registry.GetTime(), (Ogre::Real) registry.GetGameTime(), (Ogre::Real) registry.GetGameDelta(), 0.0f ) );

    if ( m_exposureUniform )
        m_exposureUniform->setGpuParameter( (Ogre::Real) exposure );
    if ( m_sunUniform || m_sunIlluminanceUniform )
    {
        Float32 direction[ 3 ] = { 0.0f, 1.0f, 0.0f }, illuminance[ 3 ] = { 0.0f, 0.0f, 0.0f };
        CHeightFogSubRenderState::GetSharedSun( direction, illuminance );
        if ( m_sunUniform )
            m_sunUniform->setGpuParameter( Ogre::Vector4( direction[ 0 ], direction[ 1 ], direction[ 2 ], 0.0f ) );
        if ( m_sunIlluminanceUniform )
            m_sunIlluminanceUniform->setGpuParameter( Ogre::Vector4( illuminance[ 0 ], illuminance[ 1 ], illuminance[ 2 ], 0.0f ) );
    }
    if ( m_sceneOcclusionUniform )
    {
        Float32 occlusion[ 4 ];
        CSceneTextureCompositor::GetSharedOcclusion( occlusion );
        m_sceneOcclusionUniform->setGpuParameter( Ogre::Vector4( occlusion[ 0 ], occlusion[ 1 ], occlusion[ 2 ], occlusion[ 3 ] ) );
    }
    for ( size_t group=0; group<m_dynamicUniforms.size(); ++group )
    {
        if ( !m_dynamicUniforms[ group ] )
            continue;
        const size_t parameter = CTransformSubRenderState::DynamicParameterIndex + group;
        m_dynamicUniforms[ group ]->setGpuParameter( GUCEF_NULL != rend && rend->hasCustomParameter( parameter ) ? rend->getCustomParameter( parameter ) : Ogre::Vector4( Ogre::Vector4::ZERO ) );
    }

    // the bounds of the mesh: the custom parameters of the renderable, else the mesh of a sub entity
    if ( m_boundsUniform && GUCEF_NULL != rend )
    {
        Ogre::Vector4 bounds( Ogre::Vector4::ZERO ), size( Ogre::Vector4::ZERO );
        if ( rend->hasCustomParameter( CTransformSubRenderState::BoundsParameterIndex ) )
        {
            bounds = rend->getCustomParameter( CTransformSubRenderState::BoundsParameterIndex );
            if ( rend->hasCustomParameter( CTransformSubRenderState::SizeParameterIndex ) )
                size = rend->getCustomParameter( CTransformSubRenderState::SizeParameterIndex );
        }
        else
        {
            const Ogre::SubEntity* subEntity = dynamic_cast< const Ogre::SubEntity* >( rend );
            if ( GUCEF_NULL != subEntity && subEntity->getParent()->getMesh() )
            {
                const Ogre::MeshPtr& mesh = subEntity->getParent()->getMesh();
                const Ogre::AxisAlignedBox& box = mesh->getBounds();
                if ( box.isFinite() )
                {
                    bounds = Ogre::Vector4( box.getCenter().x, box.getCenter().y, box.getCenter().z, mesh->getBoundingSphereRadius() );
                    size = Ogre::Vector4( box.getSize().x, box.getSize().y, box.getSize().z, 0.0f );
                }
            }
        }
        m_boundsUniform->setGpuParameter( bounds );
        if ( m_sizeUniform )
            m_sizeUniform->setGpuParameter( size );
    }
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphUniforms::GetMaterialParameter( const CORE::CString& material, const CORE::CString& parameter, Float32 value[ 4 ] )
{GUCEF_TRACE;

    const Ogre::MaterialPtr source = Ogre::MaterialManager::getSingleton().getByName( material.STL_String(), Ogre::RGN_AUTODETECT );
    if ( !source )
        return false;
    const TParameterMap* setParameters = GetSetParameters( source.get() );
    return ( GUCEF_NULL != setParameters && ReadGiven( *setParameters, parameter.STL_String(), value ) ) || ReadParameterOfScript( *source, parameter, value );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialGraphUniforms::SetMaterialParameter( const CORE::CString& material, const CORE::CString& parameter, const Float32 value[ 4 ] )
{GUCEF_TRACE;

    const Ogre::MaterialPtr target = Ogre::MaterialManager::getSingleton().getByName( material.STL_String(), Ogre::RGN_AUTODETECT );
    Float32 current[ 4 ];
    if ( !target || !GetMaterialParameter( material, parameter, current ) )
        return false;
    TParameterMap* setParameters = GetSetParameters( target.get() );
    if ( GUCEF_NULL == setParameters )
    {
        TParameterMapPtr created = std::allocate_shared< TParameterMap >( gucef_allocator< TParameterMap >() );
        setParameters = created.get();
        target->getTechnique( 0 )->getUserObjectBindings().setUserAny( SetParametersKey, Ogre::Any( created ) );
    }
    (*setParameters)[ parameter.STL_String() ].assign( value, value + 4 );
    return true;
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
