/*
 *  AssetConverterLib: how a model is put together from parts of an asset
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

#ifndef ASSETCONVERTERLIB_CARRANGEMODELSETTINGS_H
#define ASSETCONVERTERLIB_CARRANGEMODELSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What CArrangeModelPostProcessor makes of an asset. As settings ("ArrangeModel" in the rules, the presets and the overrides of a pack):
 *
 *      "ArrangeModel": { "nodes": [ "Gate_*" ], "withoutMaterials": [ "Glass" ], "turn": [ 0, 90, 0 ], "fit": [ 2, 0, 2 ], "origin": "ground" }
 *
 *  Which parts of the asset the model has:
 *  - nodes: names of nodes, "*" and "?" free; each brings what is below it. Without it the model has all of them.
 *  - withoutNodes: names of nodes that are left out with what is below them.
 *  - withoutMaterials: names of materials whose triangles are left out.
 *  - clip: { "low": [ x, y, z ], "high": [ x, y, z ] }: what is between the two corners stays, triangles over the border are cut.
 *
 *  Where it stands and how large it is, in this order:
 *  - turn: degrees about x, y and z, in that order; one number turns about y.
 *  - origin: what becomes the origin: "ground" (default) the middle of the footprint at the lowest point, "centre" the middle, "source" the origin of the
 *    asset, or [ x, y, z ]. Like "clip" in metres of the turned asset.
 *  - fit: the largest width, height and length in metres, 0 for any: the model is scaled evenly until it touches the first of them.
 *  - scale: a factor on top of that.
 *  - stretch: factors along x, y and z on top of that, for a model that may lose its proportions.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CArrangeModelSettings
{
    public:

    enum EOrigin
    {
        ORIGIN_GROUND = 0,
        ORIGIN_CENTRE,
        ORIGIN_SOURCE,
        ORIGIN_POINT
    };
    typedef enum EOrigin TOrigin;

    CORE::CString::StringVector m_nodes;
    CORE::CString::StringVector m_withoutNodes;
    CORE::CString::StringVector m_withoutMaterials;
    bool m_hasClip;
    Float32 m_clipLow[ 3 ];
    Float32 m_clipHigh[ 3 ];
    Float32 m_turn[ 3 ];
    TOrigin m_origin;
    Float32 m_originPoint[ 3 ];
    Float32 m_fit[ 3 ];
    Float32 m_scale;
    Float32 m_stretch[ 3 ];
    bool m_isGiven;               /**< the settings ask for something: a model is made */

    CArrangeModelSettings( void );

    ~CArrangeModelSettings();

    /** Reads what the node has; false, with the problem, for a value that is not allowed or a member that is not known */
    bool Deserialize( const CORE::CDataNode& node, CORE::CString& problem );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CARRANGEMODELSETTINGS_H ? */
