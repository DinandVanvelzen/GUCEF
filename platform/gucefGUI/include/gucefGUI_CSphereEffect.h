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

#ifndef GUCEF_GUI_CSPHEREEFFECT_H
#define GUCEF_GUI_CSPHEREEFFECT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CSPHERESHADER_H
#include "gucefVECTORGFX_CSphereShader.h"
#define GUCEF_VECTORGFX_CSPHERESHADER_H
#endif /* GUCEF_VECTORGFX_CSPHERESHADER_H ? */

#ifndef GUCEF_GUI_CGUIEFFECT_H
#include "gucefGUI_CGuiEffect.h"
#define GUCEF_GUI_CGUIEFFECT_H
#endif /* GUCEF_GUI_CGUIEFFECT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CGUIContext;

/**
 *  Draws the spheres of a VECTORGFX::CSphereShader (lit and glowing spheres) as an effect of a context on its GPU: the program of a setup
 *  registered once as an effect, the packed maps of a kind as cube textures, and per draw the parameters of an instance at its turn.
 *  Draw with CDrawSurface::DrawEffect() over the square of CSphereShader::GetPictureSize(); the GPU renders it at the device pixels
 *  it covers, at any size, without work on the CPU per frame. Whether the context can: CGUIContext::IsEffectAvailable().
 */
class GUCEF_GUI_PUBLIC_CPP CSphereEffect
{
    public:

    /** The effect of the name that draws the spheres of the setup of the shader; false when it is not set up */
    static bool MakeEffect( const CString& name, const VECTORGFX::CSphereShader& shader, CGuiEffect& effect );

    /** Registers the effect of MakeEffect() with the context (again: replaces it) */
    static bool RegisterEffect( CGUIContext& context, const CString& name, const VECTORGFX::CSphereShader& shader );

    /** Registers packed maps (CSphereShader::PackGpuMaps()) as the textures GetTextureAlias( alias, 0 .. ) */
    static bool RegisterMaps( CGUIContext& context, const CString& alias, const VECTORGFX::CSphereGpuMaps& maps );

    /** Removes the textures of maps registered under the alias */
    static void UnregisterMaps( CGUIContext& context, const CString& alias );

    /** The alias of texture 'index' of the maps of an alias */
    static CString GetTextureAlias( const CString& alias, UInt32 index );

    /**
     *  The parameters of the effect of the name to draw the instance from the maps registered under 'mapsAlias', as
     *  CSphereShader::GetGpuValues() takes them, also 'side' and 'centre' to place the sphere in the square drawn. Only the number of the
     *  textures of 'maps' is used: the caller may drop their pixels once registered. False when the effect is not registered or does not
     *  belong to the shader
     */
    static bool MakeParameters( const CGUIContext& context, const CString& effect, const CString& mapsAlias,
                                const VECTORGFX::CSphereShader& shader, const VECTORGFX::CSphereGpuMaps& maps,
                                const VECTORGFX::CSphereInstance& instance, Float64 radius, Float64 turn, bool lightsOn,
                                UInt32 maxSupersampling, const Float64* light, CEffectParameters& parameters,
                                Float64 side = 0.0, Float64 centre = 0.0 );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CSPHEREEFFECT_H ? */
