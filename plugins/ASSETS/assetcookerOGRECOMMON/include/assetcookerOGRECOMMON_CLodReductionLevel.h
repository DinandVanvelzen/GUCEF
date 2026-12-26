/*
 *  assetcookerOGRECOMMON: a generated level of detail of the reduction plan of a mesh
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

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONLEVEL_H
#define GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONLEVEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#include "AssetConverterLib_CMeshSimplifyWeights.h"
#define ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H
#endif /* ASSETCONVERTERLIB_CMESHSIMPLIFYWEIGHTS_H ? */

#ifndef GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#include "assetcookerOGRECOMMON_macros.h"
#define GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H
#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A generated level of detail of a CLodReductionPlan */
class GUCEF_ASSETCOOKER_OGRECOMMON_PRIVATE_CPP CLodReductionLevel
{
    public:

    CLodReductionLevel( void );

    /** The LOD index of the level in the source */
    UInt32 GetLodIndex( void ) const;

    void SetLodIndex( UInt32 index );

    /** The part of the measured quantity of the mesh that the level keeps */
    Float32 GetTarget( void ) const;

    void SetTarget( Float32 part );

    /** The part of the vertices that the reduction of the generator is asked to keep, which measuring corrects towards the target */
    Float32 GetRemaining( void ) const;

    void SetRemaining( Float32 part );

    /** The screen relative height at which the level starts */
    Float32 GetHeight( void ) const;

    void SetHeight( Float32 height );

    /** The pixel error that the height follows from when the source states none */
    Float32 GetPixelError( void ) const;

    void SetPixelError( Float32 pixels );

    /** The deviation that the source limits the level to, in centimetres; 0 for no limit */
    Float32 GetMaxDeviation( void ) const;

    void SetMaxDeviation( Float32 deviation );

    /** What the reduction weighs otherwise than the rules of the cooker have it */
    const ASSETCONVERTER::CMeshSimplifyWeights& GetWeights( void ) const;

    void SetWeights( const ASSETCONVERTER::CMeshSimplifyWeights& weights );

    /** The level of the mesh that was made of this level; 0 when the generator made none */
    UInt32 GetMeshLevel( void ) const;

    void SetMeshLevel( UInt32 level );

    /** Whether the measured quantity is the number of vertices, else that of the triangles */
    bool MeasuresVertices( void ) const;

    void SetMeasuresVertices( bool vertices );

    /** Whether the source states the height */
    bool IsHeightStated( void ) const;

    void SetHeightStated( bool stated );

    private:

    UInt32 m_lodIndex;
    Float32 m_target;
    Float32 m_remaining;
    Float32 m_height;
    Float32 m_pixelError;
    Float32 m_maxDeviation;
    UInt32 m_meshLevel;
    bool m_measuresVertices;
    bool m_heightStated;
    ASSETCONVERTER::CMeshSimplifyWeights m_weights;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETCOOKER_OGRECOMMON_CLODREDUCTIONLEVEL_H ? */
