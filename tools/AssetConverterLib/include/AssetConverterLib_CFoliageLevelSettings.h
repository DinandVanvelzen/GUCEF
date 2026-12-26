/*
 *  AssetConverterLib: the settings of the levels of detail of trees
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

#ifndef ASSETCONVERTERLIB_CFOLIAGELEVELSETTINGS_H
#define ASSETCONVERTERLIB_CFOLIAGELEVELSETTINGS_H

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
 *  The settings of the step "FoliageLevels" (CFoliageLevelsPostProcessor), with their defaults:
 *
 *      "FoliageLevels": { "enabled": true, "minRadius": 2, "screenRelativeHeight": 0.22, "triangles": 400, "maxClusters": 40, "atlasSize": 1024, "texelsPerUnit": 80,
 *                         "maxCorners": 8, "lowestElevation": 35, "removeUnseen": true, "matte": true }
 *
 *  - enabled: false leaves the levels of a tree as they are.
 *  - minRadius: the radius of the sphere around a mesh from which its foliage counts as that of a tree. Smaller plants need no level of their own.
 *  - screenRelativeHeight: the cluster level takes over where the sphere around the tree is smaller on the screen than this part of its height.
 *  - triangles: of the cluster level, the trunk included.
 *  - maxClusters: the groups that the leaves are put into at most; a group can get a second plane.
 *  - atlasSize: the largest side of the textures, a power of two. A smaller one is used when it has enough texels.
 *  - texelsPerUnit: the texels per unit of length that are enough.
 *  - maxCorners: of the outline of a plane, 4 to 16.
 *  - lowestElevation: of the camera above the horizon, in degrees. A plane whose back it can see gets a second side.
 *  - removeUnseen: the first level loses the cards that no view and no light from 15 degrees above the horizon reaches.
 *  - matte: the leaves reflect nothing like a mirror (KHR_materials_specular with the factor 0), in all levels. The normals of cards are those of the crown, so many face
 *    away from the camera where the card is seen: there they would show the sky, each level in its own way.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CFoliageLevelSettings
{
    public:

    bool m_enabled;
    Float32 m_minRadius;
    Float32 m_screenRelativeHeight;
    UInt32 m_triangles;
    UInt32 m_maxClusters;
    UInt32 m_atlasSize;
    Float32 m_texelsPerUnit;
    UInt32 m_maxCorners;
    Float32 m_lowestElevation;
    bool m_removesUnseen;
    bool m_isMatte;

    CFoliageLevelSettings( void );

    ~CFoliageLevelSettings();

    void Serialize( CORE::CDataNode& node ) const;

    /** Reads what the node has over the values there are; false, with the problem, for a value that is not allowed */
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

#endif /* ASSETCONVERTERLIB_CFOLIAGELEVELSETTINGS_H ? */
