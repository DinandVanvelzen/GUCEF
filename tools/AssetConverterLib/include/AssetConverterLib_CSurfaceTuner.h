/*
 *  AssetConverterLib: makes the colours of a baked texture easier to read from above and from afar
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

#ifndef ASSETCONVERTERLIB_CSURFACETUNER_H
#define ASSETCONVERTERLIB_CSURFACETUNER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#include "AssetConverterLib_CSurfaceTransferSettings.h"
#define ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H
#endif /* ASSETCONVERTERLIB_CSURFACETRANSFERSETTINGS_H ? */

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
 *  What the colour of a baked texture is multiplied with, by the strengths of CSurfaceTransferSettings:
 *  - colourOcclusion: a place that no light reaches loses this part of its colour, as an occlusion map only takes from the light from all sides;
 *  - heightGradient: the lowest point of the model gets darker by this part and the highest one lighter by half of it;
 *  - curvature: edges get lighter by this part and creases darker, in place of details that are smaller than a texel.
 *  A strength of 0 changes nothing. Colours do not get lighter than white.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CSurfaceTuner
{
    public:

    explicit CSurfaceTuner( const CSurfaceTransferSettings& settings );

    ~CSurfaceTuner();

    bool IsActive( void ) const;

    bool UsesOcclusion( void ) const    { return m_colourOcclusion > 0.0f; }

    bool UsesCurvature( void ) const    { return m_curvature > 0.0f; }

    /**
     *  @param occlusion 1 where all light arrives, 0 for none
     *  @param height 0 for the lowest point of the model, 1 for the highest
     *  @param curvature 1 for an edge, 0 for a flat or smooth place, -1 for a crease
     *  @return the factor for the linear colour
     */
    Float32 GetFactor( Float32 occlusion, Float32 height, Float32 curvature ) const;

    /** The strengths in use, for a report: "occlusion 0.35, height 0.1, curvature 0.1"; empty for none */
    CORE::CString ToString( void ) const;

    private:

    Float32 m_colourOcclusion;
    Float32 m_heightGradient;
    Float32 m_curvature;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CSURFACETUNER_H ? */
