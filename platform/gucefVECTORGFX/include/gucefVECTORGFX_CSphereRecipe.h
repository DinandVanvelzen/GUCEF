/*
 *  gucefVECTORGFX: GUCEF module providing vector graphics: shapes, paints, rasterizing and drawings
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

#ifndef GUCEF_VECTORGFX_CSPHERERECIPE_H
#define GUCEF_VECTORGFX_CSPHERERECIPE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#include "gucefVECTORGFX_CDrawingParameters.h"
#define GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H
#endif /* GUCEF_VECTORGFX_CDRAWINGPARAMETERS_H ? */

#ifndef GUCEF_VECTORGFX_SDRAWINGPARAMETERRULE_H
#include "gucefVECTORGFX_SDrawingParameterRule.h"
#define GUCEF_VECTORGFX_SDRAWINGPARAMETERRULE_H
#endif /* GUCEF_VECTORGFX_SDRAWINGPARAMETERRULE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace VECTORGFX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A recipe of a sphere: a drawing document ("gupvgfx", from any codec) with 'params', 'rules' and a node of the type "sphere" among
 *  its 'nodes'. The sphere node holds a field graph ('field', see CFieldGraph) and the settings of the shading: lighting, the colour of
 *  the surface (a lookup table by elevation, humidity and temperature, or a ramp over a channel), relief, polar caps, open liquid, clouds with
 *  their shadows, light of its own (light on the dark side, glowing cracks), an atmosphere, and for a glowing sphere its surface and aura. Values can name
 *  parameters ("$name") and be expressions ("=..."), so one recipe serves a family of spheres: the caller gives the parameters of a kind.
 */
class GUCEF_VECTORGFX_PUBLIC_CPP CSphereRecipe
{
    public:

    CSphereRecipe( void );

    void Clear( void );

    /** Reads the document; false (and a logged error) when it is not a drawing or has no sphere node */
    bool Read( const CORE::CDataNode& document );

    bool IsValid( void ) const;

    /** The parameters to render with: the defaults, the values of the rules that hold, and the values of the caller over those */
    void ResolveParameters( const CDrawingParameters& caller, CDrawingParameters& parameters ) const;

    const CDrawingParameters& GetDefaults( void ) const;

    /** The sphere node, as read */
    const CORE::CDataNode& GetSphereNode( void ) const;

    private:

    bool m_valid;
    CDrawingParameters m_defaults;
    GUCEF::vector< SDrawingParameterRule > m_rules;
    CORE::CDataNode m_sphere;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHERERECIPE_H ? */
