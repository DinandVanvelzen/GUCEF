/*
 *  pluginglueOGRE: The plain values of a material without a graph that can change while it is drawn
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

#include "OgreMaterial.h"
#include "OgreMaterialManager.h"
#include "OgrePass.h"
#include "OgreShaderGenerator.h"
#include "OgreShaderRenderState.h"
#include "OgreTechnique.h"

#ifndef GUCEF_MATH_CTMATHCONSTANTS_H
#include "gucefMATH_CTMathConstants.h"
#define GUCEF_MATH_CTMATHCONSTANTS_H
#endif /* GUCEF_MATH_CTMATHCONSTANTS_H ? */

#ifndef GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#include "gucefSFX_CLevelSequenceDefinition.h"
#define GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H
#endif /* GUCEF_SFX_CLEVELSEQUENCEDEFINITION_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALFACTORS_H
#include "pluginglueOGRE_CMaterialFactors.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALFACTORS_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALFACTORS_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#include "pluginglueOGRE_CMaterialGraphSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CMATERIALGRAPHSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#include "pluginglueOGRE_CPbrLightingSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CPBRLIGHTINGSUBRENDERSTATE_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATE_H
#include "pluginglueOGRE_CSurfaceFactorSubRenderState.h"
#define GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CSURFACEFACTORSUBRENDERSTATE_H ? */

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

typedef SFX::CLevelSequenceDefinition TDefinition;

/** How a pass holds the factors */
enum EPassKind
{
    PASSKIND_NONE = 0,          /**< not at all: a graph, a decal, a particle */
    PASSKIND_METALROUGHNESS,
    PASSKIND_VERTEXLIT,
    PASSKIND_UNLIT
};
typedef enum EPassKind TPassKind;

/*-------------------------------------------------------------------------*/

TPassKind
GetKind( const Ogre::Material& material, unsigned short pass )
{GUCEF_TRACE;

    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    const Ogre::String& scheme = Ogre::RTShader::ShaderGenerator::DEFAULT_SCHEME_NAME;
    const Ogre::RTShader::RenderState* renderState = GUCEF_NULL != generator && generator->hasRenderState( scheme ) ?
        generator->getRenderState( scheme, material.getName(), material.getGroup(), pass ) : GUCEF_NULL;
    if ( GUCEF_NULL != renderState )
    {
        const Ogre::RTShader::SubRenderStateList& states = renderState->getSubRenderStates();
        bool isMetalRoughness = false;
        bool isUnlit = false;
        for ( size_t i=0; i<states.size(); ++i )
        {
            const Ogre::String& type = states[ i ]->getType();
            const CMaterialGraphSubRenderState* graph = dynamic_cast< const CMaterialGraphSubRenderState* >( states[ i ] );
            if ( GUCEF_NULL != graph )
                return PASSKIND_NONE;
            isMetalRoughness = isMetalRoughness || Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING == type || CPbrLightingSubRenderState::GetTypeName() == type;
            const CSurfaceFactorSubRenderState* factor = dynamic_cast< const CSurfaceFactorSubRenderState* >( states[ i ] );
            isUnlit = isUnlit || ( GUCEF_NULL != factor && factor->GetEmissiveUnit().empty() );
        }
        if ( isMetalRoughness )
            return PASSKIND_METALROUGHNESS;
        if ( isUnlit )
            return PASSKIND_UNLIT;
    }
    return material.getTechnique( 0 )->getPass( pass )->getLightingEnabled() ? PASSKIND_VERTEXLIT : PASSKIND_NONE;
}

/*-------------------------------------------------------------------------*/

Float32
ToPass( Float32 linear )
{GUCEF_TRACE;

    return linear > 0.0f ? (Float32) pow( (Float64) linear, 1.0 / 2.2 ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

Float32
FromPass( Float32 encoded )
{GUCEF_TRACE;

    return encoded > 0.0f ? (Float32) pow( (Float64) encoded, 2.2 ) : 0.0f;
}

/*-------------------------------------------------------------------------*/

bool
GetFromPass( const Ogre::Pass& pass, TPassKind kind, const CORE::CString& factor, Float32 value[ 4 ] )
{GUCEF_TRACE;

    const bool isEncoded = PASSKIND_VERTEXLIT != kind;
    if ( TDefinition::BaseColourFactor == factor )
    {
        const Ogre::ColourValue& colour = pass.getDiffuse();
        for ( UInt32 c=0; c<3; ++c )
            value[ c ] = isEncoded ? FromPass( colour[ c ] ) : ( PASSKIND_VERTEXLIT == kind ? colour[ c ] * MATH::CTMathConstants< Float32 >::Pi() : colour[ c ] );
        value[ 3 ] = colour.a;
        return true;
    }
    if ( TDefinition::EmissiveFactor == factor && PASSKIND_UNLIT != kind )
    {
        const Ogre::ColourValue& colour = pass.getSelfIllumination();
        for ( UInt32 c=0; c<3; ++c )
            value[ c ] = isEncoded ? FromPass( colour[ c ] ) : colour[ c ];
        value[ 3 ] = 0.0f;
        return true;
    }
    const bool isMetallic = TDefinition::MetallicFactor == factor;
    if ( PASSKIND_METALROUGHNESS != kind || ( !isMetallic && TDefinition::RoughnessFactor != factor ) )
        return false;
    value[ 0 ] = FromPass( isMetallic ? pass.getSpecular().g : pass.getSpecular().r );
    value[ 1 ] = value[ 2 ] = value[ 3 ] = 0.0f;
    return true;
}

/*-------------------------------------------------------------------------*/

void
SetInPass( Ogre::Pass& pass, TPassKind kind, const CORE::CString& factor, const Float32 value[ 4 ] )
{GUCEF_TRACE;

    const bool isEncoded = PASSKIND_VERTEXLIT != kind;
    if ( TDefinition::BaseColourFactor == factor )
    {
        Ogre::ColourValue colour( value[ 0 ], value[ 1 ], value[ 2 ], value[ 3 ] );
        if ( PASSKIND_VERTEXLIT == kind )
            pass.setAmbient( colour );
        for ( UInt32 c=0; c<3; ++c )
            colour[ c ] = isEncoded ? ToPass( value[ c ] ) : ( PASSKIND_VERTEXLIT == kind ? value[ c ] / MATH::CTMathConstants< Float32 >::Pi() : value[ c ] );
        pass.setDiffuse( colour );
    }
    else
    if ( TDefinition::EmissiveFactor == factor )
        pass.setSelfIllumination( isEncoded ? Ogre::ColourValue( ToPass( value[ 0 ] ), ToPass( value[ 1 ] ), ToPass( value[ 2 ] ) ) : Ogre::ColourValue( value[ 0 ], value[ 1 ], value[ 2 ] ) );
    else
    {
        Ogre::ColourValue specular = pass.getSpecular();
        specular[ TDefinition::MetallicFactor == factor ? 1 : 0 ] = ToPass( value[ 0 ] );
        pass.setSpecular( specular );
    }
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
FindMaterial( const CORE::CString& material )
{GUCEF_TRACE;

    const Ogre::MaterialPtr found = Ogre::MaterialManager::getSingleton().getByName( material.STL_String(), Ogre::RGN_AUTODETECT );
    return found && 0 != found->getNumTechniques() && 0 != found->getTechnique( 0 )->getNumPasses() ? found : Ogre::MaterialPtr();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CMaterialFactors::GetValue( const CORE::CString& material, const CORE::CString& factor, Float32 value[ 4 ] )
{GUCEF_TRACE;

    const Ogre::MaterialPtr source = FindMaterial( material );
    if ( !source )
        return false;
    const TPassKind kind = GetKind( *source, 0 );
    return PASSKIND_NONE != kind && GetFromPass( *source->getTechnique( 0 )->getPass( 0 ), kind, factor, value );
}

/*-------------------------------------------------------------------------*/

bool
CMaterialFactors::SetValue( const CORE::CString& material, const CORE::CString& factor, const Float32 value[ 4 ] )
{GUCEF_TRACE;

    const Ogre::MaterialPtr target = FindMaterial( material );
    Float32 current[ 4 ];
    if ( !target )
        return false;
    const TPassKind kind = GetKind( *target, 0 );
    if ( PASSKIND_NONE == kind || !GetFromPass( *target->getTechnique( 0 )->getPass( 0 ), kind, factor, current ) )
        return false;
    // the techniques with generated programs have passes of their own
    for ( unsigned short t=0; t<target->getNumTechniques(); ++t )
        if ( 0 != target->getTechnique( t )->getNumPasses() )
            SetInPass( *target->getTechnique( t )->getPass( 0 ), kind, factor, value );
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
