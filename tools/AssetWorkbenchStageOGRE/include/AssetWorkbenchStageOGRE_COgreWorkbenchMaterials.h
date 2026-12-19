/*
 *  AssetWorkbenchStageOGRE: the materials and textures the views draw with themselves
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

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHMATERIALS_H
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHMATERIALS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_MACROS_H
#include "AssetWorkbenchStageOGRE_macros.h"
#define ASSETWORKBENCHSTAGEOGRE_MACROS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The few materials and the textures that the views of Ogre 1.x make for themselves, in the internal resource group of Ogre:
 *    - Lines: unlit, the colour of the vertices, for the grid, the axes, the bounds, the normals and the bones;
 *    - UvChecker: a lit checkerboard that shows how the texture coordinates lie on a surface;
 *    - VertexColours: unlit, the colour of the vertices;
 *    - TransparencyChecker: unlit, two greys in squares, behind everything: what shows through a transparent photo.
 *  They have no shader programs: the shader generator of Ogre makes them. Ensure() makes what is not there yet and can be
 *  called as often as needed; the materials go with the Root of Ogre.
 */
class ASSETWORKBENCHSTAGEOGRE_PUBLIC_CPP COgreWorkbenchMaterials
{
    public:

    static const CORE::CString LinesMaterialName;
    static const CORE::CString UvCheckerMaterialName;
    static const CORE::CString VertexColoursMaterialName;
    static const CORE::CString UvCheckerTextureName;
    static const CORE::CString TransparencyCheckerMaterialName;
    static const CORE::CString TransparencyCheckerTextureName;
    /** The heat map of skin weights: a lit material that reads the ramp at the heat coordinate of COgreSkinWeightDisplay */
    static const CORE::CString WeightHeatMaterialName;
    /** The colour ramp of the heat map, with a contour line every 0.1 */
    static const CORE::CString WeightRampTextureName;
    /** A lit material that shows the colours of the vertices: the mode "dominant bone" */
    static const CORE::CString DominantBoneMaterialName;

    /** Makes the materials and the texture; false when Ogre has no Root or no render system to make them in yet */
    static bool Ensure( void );

    /** Takes them out again (the materials may be used by objects that are still around: destroy those first) */
    static void Release( void );

    private:

    COgreWorkbenchMaterials( void );
    COgreWorkbenchMaterials( const COgreWorkbenchMaterials& src );
    COgreWorkbenchMaterials& operator=( const COgreWorkbenchMaterials& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHMATERIALS_H ? */
