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

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#include "pluginglueOGRE_CMaterialGraphCompiler.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHCOMPILER_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#include "pluginglueOGRE_CMaterialParameterCollectionRegistry.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALPARAMETERCOLLECTIONREGISTRY_H ? */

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
    , m_boundsUniform()
    , m_sizeUniform()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CMaterialGraphUniforms::CMaterialGraphUniforms( const CMaterialGraphUniforms& src )
    : m_parameterUniforms()
    , m_collectionUniforms()
    , m_timeUniform()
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
}

/*-------------------------------------------------------------------------*/

void
CMaterialGraphUniforms::Update( const MATERIAL::CMaterialGraph& graph, const TGraphParameterMap& givenParameters, const Ogre::Renderable* rend ) const
{GUCEF_TRACE;

    // the parameters: the default of the graph, or the value the material gives
    size_t index = 0;
    for ( const CORE::CDataNode* p = graph.parameters.GetFirstChild(); GUCEF_NULL != p && index < m_parameterUniforms.size(); p = p->GetNext(), ++index )
    {
        if ( !m_parameterUniforms[ index ] )
            continue;
        Float32 value[ 4 ] = { 0.0f, 0.0f, 0.0f, 0.0f };
        ReadDefault( *p, value );
        TGraphParameterMap::const_iterator given = givenParameters.find( p->GetAttributeValueOrChildValueByName( "name" ).AsString().STL_String() );
        if ( given != givenParameters.end() )
        {
            const TFloatVector& values = (*given).second;
            for ( size_t k=0; k<4; ++k )
                value[ k ] = 1 == values.size() ? values[ 0 ] : ( k < values.size() ? values[ k ] : 0.0f );
        }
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
