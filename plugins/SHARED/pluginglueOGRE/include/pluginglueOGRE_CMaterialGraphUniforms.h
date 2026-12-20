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

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderParameter.h"
#include "OgreShaderProgram.h"

#ifndef GUCEF_MATERIAL_CMATERIALGRAPH_H
#include "gucefMATERIAL_CMaterialGraph.h"
#define GUCEF_MATERIAL_CMATERIALGRAPH_H
#endif /* GUCEF_MATERIAL_CMATERIALGRAPH_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_MACROS_H
#include "pluginglueOGRE_macros.h"
#define GUCEF_PLUGINGLUE_OGRE_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_MACROS_H ? */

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
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The uniforms that CMaterialGraphCompiler makes in a program for a graph (the parameters, the collection entries, the
 *  time and the bounds of the mesh) and their values per renderable: a parameter has the value of SetMaterialParameter(), else
 *  the value the material gives, else the default of the graph; a collection entry the value of CMaterialParameterCollectionRegistry, else the default of the
 *  entry; the time the real and game seconds of the registry clock; the bounds the custom parameters
 *  CTransformSubRenderState::BoundsParameterIndex / SizeParameterIndex of the renderable, else the bounds of the mesh of a
 *  sub entity. Used by the vertex program of GUCEF_Transform and the pixel program of GucefMaterialGraph.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CMaterialGraphUniforms
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::map< Ogre::String, TFloatVector > TGraphParameterMap;

    CMaterialGraphUniforms( void );

    /** A copy has no uniforms: they belong to the program they were found in */
    CMaterialGraphUniforms( const CMaterialGraphUniforms& src );

    ~CMaterialGraphUniforms();

    /** Forgets the uniforms: they belong to the program they were found in */
    CMaterialGraphUniforms& operator=( const CMaterialGraphUniforms& src );

    /** Forgets the uniforms of an earlier program */
    void Clear( void );

    /** The per object uniforms of the bounds of the mesh (centre + radius) and of its size, made in the program when needed */
    void ResolveBounds( Ogre::RTShader::Program& program                    ,
                        Ogre::RTShader::UniformParameterPtr& bounds         ,
                        Ogre::RTShader::UniformParameterPtr& size           );

    /**
     *  Finds the uniforms of the parameters, collection entries and time of the graph that the compiler made in the program;
     *  'uniformPrefix' is the prefix the compiler was given (CMaterialGraphCompiler::CompileTerrainLayer)
     */
    void Resolve( const MATERIAL::CMaterialGraph& graph, Ogre::RTShader::Program& program, const Ogre::String& uniformPrefix = Ogre::String() );

    /** Sets the values of the uniforms for a renderable; 'exposure' is the scale that the program multiplies its colour with */
    void Update( const MATERIAL::CMaterialGraph& graph, const TGraphParameterMap& givenParameters, const Ogre::Renderable* rend, Float32 exposure = 1.0f ) const;

    /**
     *  The value of a parameter of the graph of a material, as its programs get it. False when there is no such material, or no graph of
     *  it has the parameter
     */
    static bool GetMaterialParameter( const CORE::CString& material, const CORE::CString& parameter, Float32 value[ 4 ] );

    /**
     *  Gives a parameter of the graph of a material another value, for all that has the material. No program is made again. The value is
     *  kept with the material, not in its script. False when there is no such material or parameter
     */
    static bool SetMaterialParameter( const CORE::CString& material, const CORE::CString& parameter, const Float32 value[ 4 ] );

    private:

    typedef GUCEF::vector< Ogre::RTShader::UniformParameterPtr > TUniformVector;

    TUniformVector m_parameterUniforms;
    TUniformVector m_collectionUniforms;
    Ogre::RTShader::UniformParameterPtr m_timeUniform;
    Ogre::RTShader::UniformParameterPtr m_exposureUniform;
    Ogre::RTShader::UniformParameterPtr m_sunUniform;
    Ogre::RTShader::UniformParameterPtr m_sunIlluminanceUniform;
    Ogre::RTShader::UniformParameterPtr m_sceneOcclusionUniform;
    TUniformVector m_dynamicUniforms;
    Ogre::RTShader::UniformParameterPtr m_boundsUniform;
    Ogre::RTShader::UniformParameterPtr m_sizeUniform;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRE */
}; /* namespace PLUGINGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHUNIFORMS_H ? */
