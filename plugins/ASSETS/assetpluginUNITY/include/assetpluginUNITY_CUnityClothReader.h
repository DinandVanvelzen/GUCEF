/*
 *  the converter of the Unity Cloth component to a simulated garment of the intermediate model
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

#ifndef GUCEF_ASSETPLUGIN_UNITY_CUNITYCLOTHREADER_H
#define GUCEF_ASSETPLUGIN_UNITY_CUNITYCLOTHREADER_H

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

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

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
 *  Converts the Cloth component (class 183) of a node that has a skinned mesh into a CAssetCloth of the scene.
 *
 *  The simulation mesh is the mesh of the node with the vertices at the same position welded (the Cloth of Unity has one
 *  coefficient per welded vertex, in the order in which the positions first occur over the submeshes); the render mapping
 *  is direct. The skinning of a simulation vertex is that of the first vertex that was welded into it. The weight maps are
 *  "maxDistance" (the m_Coefficients maxDistance) and "collisionSphereDistance"; a vertex whose maxDistance is not limited
 *  (float maximum) gets a value that is a million times the largest limited distance in the map "maxDistance". The tethers
 *  run from every vertex that moves (maxDistance above 0) to the nearest vertex that does not (maxDistance 0), measured
 *  along the edges of the simulation mesh, when m_UseTethers is set.
 *
 *  Parameters, by the names that CClothSolver reads: m_StretchingStiffness -> edgeStiffness, m_BendingStiffness ->
 *  bendingStiffness, m_UseGravity -> gravityScale (0 or 1), maxDistance (low 0, high the largest limited distance, map
 *  "maxDistance"), collisionSphereDistance -> backstopRadius and backstopDistance (the sphere that a vertex stays out of
 *  touches the skinned surface from behind; map "collisionSphereDistance"), m_Damping -> damping, m_Friction -> friction,
 *  m_WorldVelocityScale -> linearVelocityScale, m_WorldAccelerationScale -> angularVelocityScale, m_SolverFrequency ->
 *  solverFrequency, m_SleepThreshold -> sleepThreshold, m_SelfCollisionDistance -> selfCollisionThickness and
 *  m_SelfCollisionStiffness -> selfCollisionStiffness (both only when the distance is above 0), tethers -> tetherStiffness 1.
 *
 *  The colliders are the nodes of the CapsuleCollider and SphereCollider components that m_CapsuleColliders and
 *  m_SphereColliders name (the components are read as colliders of their nodes by the prefab reader). A sphere pair has no
 *  tapered capsule in the intermediate: the two spheres collide on their own.
 *
 *  What the solver has no counterpart for is kept in the extras of the cloth, member "unity" (m_ExternalAcceleration,
 *  m_RandomAcceleration, m_CollisionMassScale, m_UseContinuousCollision, m_UseVirtualParticles with the virtual particle
 *  weights and indices, the number of self and inter collision indices, the sphere pairs) and returned as notes.
 */
class GUCEF_ASSETPLUGIN_UNITY_EXPORT_CPP CUnityClothReader
{
    public:

    static const Int32 ClothClassId = 183;

    /** The node of every object ID of the file, as the prefab reader keeps it */
    typedef GUCEF::map< Int64, Int32 > TObjectNodeMap;

    /** The distance of a vertex without a limit, in the weight map "maxDistance", as a multiple of the largest limited distance */
    static const Float32 UnlimitedDistanceFactor;

    /**
     *  Adds the cloth of 'body' on 'node' to the scene. The mesh of the node must be a skinned mesh of the scene. Returns the
     *  index of the cloth, or -1 with 'problem' when there is none ('notes' tells what the conversion did not carry, also
     *  when it succeeds).
     */
    static Int32 AddCloth( const CORE::CDataNode& body, UInt32 node, const TObjectNodeMap& objectNodes, ASSETCONVERTER::CAssetScene& scene,
                           CORE::CString::StringVector& notes, CORE::CString& problem );

    private:

    CUnityClothReader( void );
    ~CUnityClothReader();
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

#endif /* GUCEF_ASSETPLUGIN_UNITY_CUNITYCLOTHREADER_H ? */
