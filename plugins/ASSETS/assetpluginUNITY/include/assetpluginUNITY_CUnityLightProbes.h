/*
 *  the light probes of a Unity scene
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTPROBES_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTPROBES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#include "assetpluginUNITY_macros.h"
#define GUCEF_ASSETPLUGIN_UNITY_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNITY_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The LightProbes object of Unity (class 258): the probes with their positions and baked coefficients, the
 *  tetrahedralisation that finds the four probes around a point, and the hull rays that extend it. CUnityLightingDataReader
 *  fills it. The coefficients are the 27 floats of SphericalHarmonicsL2 as stored: red 0..8, green 9..17, blue 18..26.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityLightProbes
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;

    TFloatVector positions;                 /**< 3 per probe */
    TFloatVector coefficients;              /**< 27 per probe, m_BakedCoefficients */
    TInt32Vector tetrahedra;                /**< 8 per cell: the 4 probe indices and the 4 neighbour cells (-1: none) */
    TFloatVector tetraMatrices;             /**< 12 per cell: the 3x4 matrix e00..e03, e10..e13, e20..e23 */
    TFloatVector hullRays;                  /**< 3 per hull ray */

    CUnityLightProbes( void );

    UInt32 GetProbeCount( void ) const;
    UInt32 GetCellCount( void ) const;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNITY */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYLIGHTPROBES_H ? */
