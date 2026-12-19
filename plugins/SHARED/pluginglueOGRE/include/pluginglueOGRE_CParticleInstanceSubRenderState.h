/*
 *  pluginglueOGRE: The sub render state of the per instance record of a mesh particle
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

#ifndef GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATE_H
#define GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATE_H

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
 *  Reads the per instance record of a mesh particle (gucef_mesh renderer of OgrePlugin_GucefParticleFX). The record is written
 *  in the texture coordinate sets after the three rows of the matrix that "transform_stage instanced t" reads:
 *    t + 3: the rectangle of the frame of the texture sheet (u0, v0, du, dv), 4 floats
 *    t + 4: the colour of the particle, 4 bytes normalised (HDR encoded when the scale of 'hdr' is given)
 *    t + 5: only with 'blend': the origin of the next frame and the blend fraction (u0, v0, fraction, 0), 4 floats
 *  The vertex program moves the texture coordinate of the first texture unit into the rectangle and multiplies the colour of the
 *  vertex with the colour of the particle. With 'blend' the pixel program samples the first texture unit at the coordinate of the next
 *  frame as well and blends the two texels by the fraction, before the texture is combined with the colour.
 *
 *  Script (in rtshader_system): gucef_particle_instance t [blend] [hdr K]. The texture coordinate sets t + 4 (t + 5 with blend)
 *  must be 7 at most.
 */
class GUCEF_PLUGINGLUE_OGRE_EXPORT_CPP CParticleInstanceSubRenderState : public Ogre::RTShader::SubRenderState
{
    public:

    /** The type name of the state and of its factory: "GucefParticleInstance" */
    static const Ogre::String& GetTypeName( void );

    /** The highest texture coordinate set of the record */
    static UInt32 GetHighestTexCoordSet( void );

    /** The texture coordinate set of the rows of the matrix is 't'; the highest set the record uses with or without 'blend' */
    static UInt32 GetLastTexCoordSet( UInt32 firstSet, bool blend );

    CParticleInstanceSubRenderState( void );
    virtual ~CParticleInstanceSubRenderState();

    virtual const Ogre::String& getType( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual int getExecutionOrder( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void copyFrom( const Ogre::RTShader::SubRenderState& rhs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool preAddToRenderState( const Ogre::RTShader::RenderState* renderState, Ogre::Pass* srcPass, Ogre::Pass* dstPass ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool createCpuSubPrograms( Ogre::RTShader::ProgramSet* programSet ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void updateGpuProgramsParams( Ogre::Renderable* rend, const Ogre::Pass* pass, const Ogre::AutoParamDataSource* source, const Ogre::LightList* lightList ) GUCEF_VIRTUAL_OVERRIDE;

    /** The texture coordinate set of the first row of the matrix (default 1) */
    void SetFirstTexCoordSet( UInt32 set );
    UInt32 GetFirstTexCoordSet( void ) const;

    /** Whether the record has the frame blend (default false) */
    void SetBlend( bool blend );
    bool IsBlend( void ) const;

    /** The scale K of the HDR encoded colour of the particle; 0: the colour is not HDR encoded (default 0) */
    void SetHdrScale( float scale );
    float GetHdrScale( void ) const;

    private:

    CParticleInstanceSubRenderState( const CParticleInstanceSubRenderState& src );
    CParticleInstanceSubRenderState& operator=( const CParticleInstanceSubRenderState& src );

    UInt32 m_firstSet;
    bool m_blend;
    float m_hdrScale;
    bool m_isLinearTexture;
    bool m_isColourTracked;
    Ogre::RTShader::UniformParameterPtr m_scaleParam;
    Ogre::RTShader::UniformParameterPtr m_outputParam;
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

#endif /* GUCEF_PLUGINGLUE_OGRE_CPARTICLEINSTANCESUBRENDERSTATE_H ? */
