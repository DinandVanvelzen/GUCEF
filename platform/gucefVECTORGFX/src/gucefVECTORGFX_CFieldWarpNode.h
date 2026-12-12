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

#ifndef GUCEF_VECTORGFX_CFIELDWARPNODE_H
#define GUCEF_VECTORGFX_CFIELDWARPNODE_H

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

/** warp: moves the points by three fbm sums (a domain warp) */
class CFieldWarpNode : public CFieldNode
{
    public:

    CFieldWarpNode( void );

    virtual bool GivesPoints( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Read( const CORE::CDataNode& node, const CFieldReadContext& c ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    Float64 m_strength;
    Float64 m_axes[ 3 ];
    CFieldNoise m_noise[ 3 ];
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CFIELDWARPNODE_H ? */
