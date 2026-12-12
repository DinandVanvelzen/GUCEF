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

#ifndef GUCEF_VECTORGFX_CFIELDCRATERSNODE_H
#define GUCEF_VECTORGFX_CFIELDCRATERSNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CFIELDNODE_H
#include "gucefVECTORGFX_CFieldNode.h"
#define GUCEF_VECTORGFX_CFIELDNODE_H
#endif /* GUCEF_VECTORGFX_CFIELDNODE_H ? */

#ifndef GUCEF_VECTORGFX_CFIELDNOISE_H
#include "gucefVECTORGFX_CFieldNoise.h"
#define GUCEF_VECTORGFX_CFIELDNOISE_H
#endif /* GUCEF_VECTORGFX_CFIELDNOISE_H ? */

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

/** craters: bowls with a raised rim, an ejecta blanket and a central peak, at several sizes */
class CFieldCratersNode : public CFieldNode
{
    public:

    /** The numbers of a scale of craters in m_scales */
    enum EScaleValue { SCALE_FREQUENCY = 0, SCALE_DENSITY, SCALE_RADIUSMIN, SCALE_RADIUSMAX, SCALE_DEPTH, SCALE_RIM, SCALE_PEAK, SCALE_VALUES };

    CFieldCratersNode( void );

    virtual bool Read( const CORE::CDataNode& node, const CFieldReadContext& c ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    UInt32 m_seed;
    Float64 m_turbulence;
    GUCEF::vector< Float64 > m_scales;      /**< SCALE_VALUES numbers per scale of craters */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CFIELDCRATERSNODE_H ? */
