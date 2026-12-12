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

#ifndef GUCEF_VECTORGFX_CSPHERECOLOURRAMP_H
#define GUCEF_VECTORGFX_CSPHERECOLOURRAMP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_SPHEREFUNCTIONS_H
#include "gucefVECTORGFX_SphereFunctions.h"
#define GUCEF_VECTORGFX_SPHEREFUNCTIONS_H
#endif /* GUCEF_VECTORGFX_SPHEREFUNCTIONS_H ? */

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

/** Colour stops of the sphere shading: linear between the stops per component, the end colours beyond them */
class CSphereColourRamp
{
    public:

    CSphereColourRamp( void );

    void Clear( void );

    /** Adds a stop after the others */
    void AddStop( Float64 position, const TSphereColour& colour );

    bool IsEmpty( void ) const;

    UInt32 GetStopCount( void ) const;

    Float64 GetStopPosition( UInt32 stop ) const;

    const TSphereColour& GetStopColour( UInt32 stop ) const;

    /** The colour at 'x'; black without stops */
    TSphereColour Sample( Float64 x ) const;

    private:

    GUCEF::vector< Float64 > m_positions;
    GUCEF::vector< TSphereColour > m_colours;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CSPHERECOLOURRAMP_H ? */
