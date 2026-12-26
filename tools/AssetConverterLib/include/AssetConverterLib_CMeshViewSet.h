/*
 *  AssetConverterLib: from where a mesh is looked at, in the poses it is shown in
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

#ifndef ASSETCONVERTERLIB_CMESHVIEWSET_H
#define ASSETCONVERTERLIB_CMESHVIEWSET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETMESH_H
#include "AssetConverterLib_CAssetMesh.h"
#define ASSETCONVERTERLIB_CASSETMESH_H
#endif /* ASSETCONVERTERLIB_CASSETMESH_H ? */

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

class CAssetScene;

/**
 *  The directions from the surface of a mesh to an eye that is at a lowest elevation or above it, all around the mesh.
 *
 *  A mesh without a skin has one pose, its vertices as they are, and the directions are those of every node that shows it, turned into the space of
 *  the mesh. Turning the model about the vertical axis changes nothing for a mesh whose scale is the same on all axes. A skinned mesh has its
 *  rest pose and up to MostClipPoses poses of the clips of the scene, with its vertices where the joints put them.
 */
class ASSETCONVERTERLIB_PRIVATE_CPP CMeshViewSet
{
    public:

    typedef MATH::TFloat32Vector3D TVector3;
    typedef GUCEF::vector< TVector3 > TVector3Vector;

    static const UInt32 MostClipPoses = 5;

    /** The nodes with a different vertical axis that are looked at at most */
    static const UInt32 MostPlaces = 16;

    CMeshViewSet( void );

    ~CMeshViewSet();

    /**
     *  @param lowestElevation in degrees above the horizon, -90 for all around
     *  @return false when no node shows the mesh, or when nodes show it in more ways than MostPlaces
     */
    bool Build( const CAssetScene& scene, UInt32 mesh, Float32 lowestElevation );

    UInt32 GetPoseCount( void ) const                           { return (UInt32) m_directions.size(); }

    /** The mesh in a pose: the submeshes and triangles are those of the mesh of the scene */
    const CAssetMesh& GetPose( UInt32 pose ) const;

    /** Of unit length, in the space of the pose; the lowest ones first per node */
    const TVector3Vector& GetDirections( UInt32 pose ) const    { return m_directions[ pose ]; }

    /** The directions in the space of the scene, in rings that are closer to each other at the lowest elevation */
    static void GetDirections( Float32 lowestElevation, TVector3Vector& directions );

    private:

    CMeshViewSet( const CMeshViewSet& src );             /**< not implemented */
    CMeshViewSet& operator=( const CMeshViewSet& src );  /**< not implemented */

    void AddPose( const CAssetScene& scene, UInt32 skin, Int32 animation, Float32 time );

    const CAssetMesh* m_mesh;                   /**< of the scene */
    GUCEF::vector< CAssetMesh > m_poses;        /**< of a skinned mesh, only with positions, indices and what tells how it is drawn */
    GUCEF::vector< TVector3Vector > m_directions;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CMESHVIEWSET_H ? */
