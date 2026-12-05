/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_ANIMATION_CMODELSPACEPOSE_H
#include "gucefANIMATION_CModelSpacePose.h"
#define GUCEF_ANIMATION_CMODELSPACEPOSE_H
#endif /* GUCEF_ANIMATION_CMODELSPACEPOSE_H ? */

#ifndef GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#include "gucefANIMATION_CAnimationParameterBlock.h"
#define GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H
#endif /* GUCEF_ANIMATION_CANIMATIONPARAMETERBLOCK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CSkeletonDefinition;
class CRigMapping;

/*-------------------------------------------------------------------------*/

/**
 *  What the procedural modifiers and generators share: readers of their settings, the
 *  resolution of bone names and rig roles to bone indices, the bind pose in model space, and small rotation helpers.
 *
 *  Settings are the members of a DataNode object as the JSON codec reads them: numbers and texts are attributes or
 *  value children, lists are array children with one value per element.
 *
 *  A bone is named by its bone name, or by a role of the rig mapping: "Role" (the first binding that maps it) or
 *  "profile.Role" (only the binding of that profile). A chain role names all its bones in order; a bone role used where
 *  a single bone is wanted gives that bone, a chain role gives its first bone. Bone names win over role ids.
 *
 *  The readers and resolvers allocate and belong to loading and binding; the rotation helpers are realtime-safe.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CProceduralSetup
{
    public:

    typedef GUCEF::vector< Float32 > TFloat32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** A number member; 'fallback' when absent. False for a member that is not a finite number */
    static bool ReadNumber( const CORE::CDataNode& settings, const char* name, Float32 fallback, Float32& value );

    /** Whether a member is given, as a value that is not empty */
    static bool HasSetting( const CORE::CDataNode& settings, const char* name );

    /** A bool member; 'fallback' when absent */
    static bool ReadBool( const CORE::CDataNode& settings, const char* name, bool fallback );

    /** A text member; empty when absent */
    static CORE::CString ReadText( const CORE::CDataNode& settings, const char* name );

    /** An array of numbers; empty and true when absent, false for an element that is not a finite number */
    static bool ReadNumberList( const CORE::CDataNode& settings, const char* name, TFloat32Vector& values );

    /** An array of three numbers; 'fallback' when absent, false for another count */
    static bool ReadVector3( const CORE::CDataNode& settings, const char* name, const MATH::TFloat32Vector3D& fallback, MATH::TFloat32Vector3D& value );

    /** An array of texts, or a single text as a list of one; empty when absent */
    static void ReadTextList( const CORE::CDataNode& settings, const char* name, CORE::CString::StringVector& values );

    /** Resolves a parameter name to an index of the type; an empty name gives InvalidIndex and true */
    static bool ResolveParameter( const CAnimationParameterBlock& parameters ,
                                  const CORE::CString& name                 ,
                                  TAnimationParameterType type              ,
                                  UInt32& index                             ,
                                  CORE::CString& problem                    );

    /**
     *  One bone by bone name or role (see the class description).
     *
     *  @return the bone index, -1 when the name resolves to nothing
     */
    static Int32 ResolveBone( const CORE::CString& name, const CSkeletonDefinition& skeleton, const CRigMapping* mapping );

    /**
     *  The bones of a name: a bone name gives that bone, a chain role all its bones in order, a bone role its bone.
     *
     *  @return false when the name resolves to nothing
     */
    static bool ResolveBones( const CORE::CString& name, const CSkeletonDefinition& skeleton, const CRigMapping* mapping, TUInt32Vector& bones );

    /** Each name of the list resolved with ResolveBones(), concatenated; false, with the name in the problem, for one that does not resolve */
    static bool ResolveBoneList( const CORE::CString::StringVector& names ,
                                 const CSkeletonDefinition& skeleton      ,
                                 const CRigMapping* mapping               ,
                                 TUInt32Vector& bones                     ,
                                 CORE::CString& problem                   );

    /** Whether every bone of the list is the parent of the next one */
    static bool IsParentChain( const CSkeletonDefinition& skeleton, const TUInt32Vector& bones );

    /** The bind pose in model space; allocates when the pose has another bone count */
    static bool GetBindModelPose( const CSkeletonDefinition& skeleton, CModelSpacePose& model );

    /** A piecewise linear curve of samples at equal spacing over [0, 1]; 1 for no samples */
    static Float32 SampleCurve( const TFloat32Vector& samples, Float32 s ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  Rotation helpers                                                    */
    /*---------------------------------------------------------------------*/

    /** The rotation of 'radians' about a unit axis */
    static MATH::TFloat32Quaternion AxisAngle( const MATH::TFloat32Vector3D& unitAxis, Float32 radians ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The shortest rotation that turns the unit vector 'from' onto the unit vector 'to'; a half turn about any perpendicular for opposite vectors */
    static MATH::TFloat32Quaternion FromTo( const MATH::TFloat32Vector3D& from, const MATH::TFloat32Vector3D& to ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The angle of a unit quaternion in [0, pi] */
    static Float32 GetAngle( const MATH::TFloat32Quaternion& rotation ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The rotation scaled down to at most 'maxRadians' about the same axis */
    static MATH::TFloat32Quaternion ClampAngle( const MATH::TFloat32Quaternion& rotation, Float32 maxRadians ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Normalised linear interpolation along the shorter arc; t = 0 gives a, 1 gives b */
    static MATH::TFloat32Quaternion Nlerp( const MATH::TFloat32Quaternion& a, const MATH::TFloat32Quaternion& b, Float32 t ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The fraction 't' of a rotation from the identity, along the shorter arc */
    static MATH::TFloat32Quaternion Scale( const MATH::TFloat32Quaternion& rotation, Float32 t ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The unit vector of 'v', 'fallback' when it is shorter than 1e-8 */
    static MATH::TFloat32Vector3D Unit( const MATH::TFloat32Vector3D& v, const MATH::TFloat32Vector3D& fallback ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Sets the model rotation of a bone: writes the local rotation that gives 'modelRotation' under the model rotation
     *  of the parent in 'model', and stores 'modelRotation' in 'model'
     */
    static void SetModelRotation( const CSkeletonDefinition& skeleton  ,
                                  UInt32 bone                          ,
                                  const MATH::TFloat32Quaternion& modelRotation ,
                                  CPose& local                         ,
                                  CModelSpacePose& model               ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  Recomputes the model transforms of the bones of a list from their parents, in the order of the list (parents
     *  first); the parents of the first must be current in 'model'
     */
    static void UpdateModel( const CSkeletonDefinition& skeleton ,
                             const UInt32* bones                 ,
                             UInt32 count                        ,
                             const CPose& local                  ,
                             CModelSpacePose& model              ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    private:

    CProceduralSetup( void );                                       /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */
