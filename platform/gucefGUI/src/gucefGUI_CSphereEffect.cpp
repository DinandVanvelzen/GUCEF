/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "gucefGUI_CSphereEffect.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CSphereEffect::MakeEffect( const CString& name, const VECTORGFX::CSphereShader& shader, CGuiEffect& effect )
{GUCEF_TRACE;

    effect.Clear();
    VECTORGFX::CSphereGpuProgram program;
    if ( !shader.GetGpuProgram( program ) )
        return false;
    effect.SetName( name );
    effect.SetSource( program.GetSource() + "\nvec4 Effect( vec2 uv )\n{\n    return SphereColour( uv, gucef_Size );\n}\n" );
    for ( UInt32 i=0; i<(UInt32)program.GetSamplers().size(); ++i )
        if ( !effect.AddSampler( program.GetSamplers()[ i ], CGuiEffect::SAMPLER_CUBE ) )
            return false;
    for ( UInt32 i=0; i<(UInt32)program.GetUniforms().size(); ++i )
    {
        const VECTORGFX::CSphereGpuUniform& u = program.GetUniforms()[ i ];
        if ( u.GetValuesPerElement() < 1 || ( u.GetValuesPerElement() > 4 && 9 != u.GetValuesPerElement() ) || !effect.AddUniform( u.GetName(), (CGuiEffect::EUniformType) u.GetValuesPerElement(), u.GetElementCount() ) )
            return false;
    }
    return effect.GetValueCount() == program.GetValueCount();
}

/*-------------------------------------------------------------------------*/

bool
CSphereEffect::RegisterEffect( CGUIContext& context, const CString& name, const VECTORGFX::CSphereShader& shader )
{GUCEF_TRACE;

    CGuiEffect effect;
    return MakeEffect( name, shader, effect ) && context.RegisterEffect( effect );
}

/*-------------------------------------------------------------------------*/

CString
CSphereEffect::GetTextureAlias( const CString& alias, UInt32 index )
{GUCEF_TRACE;

    return alias + "#" + CORE::ToString( index );
}

/*-------------------------------------------------------------------------*/

bool
CSphereEffect::RegisterMaps( CGUIContext& context, const CString& alias, const VECTORGFX::CSphereGpuMaps& maps )
{GUCEF_TRACE;

    if ( alias.IsNULLOrEmpty() || maps.GetTextures().empty() || 0 == maps.GetLevelCount() )
        return false;
    CTextureDescription description;
    description.SetType( CTextureDescription::TEXTURETYPE_CUBE );
    description.SetLinear( true );
    description.SetMipmaps( true );
    description.SetLevels( maps.GetLevelCount() );
    for ( UInt32 t=0; t<(UInt32)maps.GetTextures().size(); ++t )
        if ( !context.RegisterTexture( GetTextureAlias( alias, t ), description, maps.GetTextures()[ t ] ) )
            return false;
    // a texture of a larger set before stays no longer
    for ( UInt32 t=(UInt32)maps.GetTextures().size(); context.HasTexture( GetTextureAlias( alias, t ) ); ++t )
        context.UnregisterTexture( GetTextureAlias( alias, t ) );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CSphereEffect::UnregisterMaps( CGUIContext& context, const CString& alias )
{GUCEF_TRACE;

    for ( UInt32 t=0; context.HasTexture( GetTextureAlias( alias, t ) ); ++t )
        context.UnregisterTexture( GetTextureAlias( alias, t ) );
}

/*-------------------------------------------------------------------------*/

bool
CSphereEffect::MakeParameters( const CGUIContext& context, const CString& effectName, const CString& mapsAlias,
                               const VECTORGFX::CSphereShader& shader, const VECTORGFX::CSphereGpuMaps& maps,
                               const VECTORGFX::CSphereInstance& instance, Float64 radius, Float64 turn, bool lightsOn,
                               UInt32 maxSupersampling, const Float64* light, CEffectParameters& parameters,
                               Float64 side, Float64 centre )
{GUCEF_TRACE;

    const CGuiEffect* effect = context.GetEffect( effectName );
    if ( GUCEF_NULL == effect )
        return false;
    effect->MakeParameters( parameters );
    if ( parameters.GetTextures().size() != maps.GetTextures().size() )
        return false;
    GUCEF::vector< Float32 > values;
    if ( !shader.GetGpuValues( maps, instance, radius, turn, lightsOn, maxSupersampling, light, values, side, centre ) || values.size() != parameters.GetValues().size() )
        return false;
    parameters.GetValues().swap( values );
    for ( UInt32 t=0; t<(UInt32)parameters.GetTextures().size(); ++t )
        parameters.GetTextures()[ t ] = GetTextureAlias( mapsAlias, t );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
