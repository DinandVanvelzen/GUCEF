/*
 *  pluginglueOGRE: The sub render state that multiplies the surface with the colour of the vertices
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "OgreShaderSubRenderState.h"
#include "OgreShaderParameter.h"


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
 *  Multiplies the colour of the surface with the colour of the vertices (VES_DIFFUSE), after the texture units and before the alpha
 *  test and the metal roughness lighting: the vertex colours tint the base colour, and their alpha the opacity, as glTF has it for
 *  COLOR_0. The colours of the vertices are linear and are not decoded, so the state belongs in a pass that works with linear
 *  colours ('lighting_stage metal_roughness' or 'colour_stage ffp linear') and that does not follow the vertex colour
 *  ('diffuse vertexcolour') as well.
 *
 *  Script (in rtshader_system): gucef_vertex_colour on | alpha; with 'alpha' the colour stays and only the opacity takes
 *  part, for the shadow caster of a masked material.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CVertexColourSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GucefVertexColour" */
    static const Ogre::String& GetTypeName( void );

    CVertexColourSubRenderState( void );
    virtual ~CVertexColourSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether only the alpha of the vertices is used (default false) */
    void SetAlphaOnly( bool isAlphaOnly );
    bool IsAlphaOnly( void ) const;

    private:

    CVertexColourSubRenderState( const CVertexColourSubRenderState& src );
    CVertexColourSubRenderState& operator=( const CVertexColourSubRenderState& src );

    bool m_isAlphaOnly;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CVERTEXCOLOURSUBRENDERSTATE_H ? */
