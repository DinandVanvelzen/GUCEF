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

#ifndef GUCEF_VECTORGFX_CFIELDSPOTNODE_H
#define GUCEF_VECTORGFX_CFIELDSPOTNODE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_VECTORGFX_CFIELDNODE_H
#include "gucefVECTORGFX_CFieldNode.h"
#define GUCEF_VECTORGFX_CFIELDNODE_H
#endif /* GUCEF_VECTORGFX_CFIELDNODE_H ? */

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

/** spot: an elliptic blob around a point on the sphere, 1 in the centre falling smoothly to 0 at the radius */
class CFieldSpotNode : public CFieldNode
{
    public:

    CFieldSpotNode( void );

    virtual bool Read( const CORE::CDataNode& node, const CFieldReadContext& c ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Evaluate( const CFieldBatch& batch, const Float64* const* inputs, Float64* output ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    Float64 m_centre[ 3 ];
    Float64 m_scale[ 3 ];
    Float64 m_radius;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VECTORGFX */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_VECTORGFX_CFIELDSPOTNODE_H ? */
