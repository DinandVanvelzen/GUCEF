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

#ifndef GUCEF_ANIMATION_CIKRIGDEFINITION_H
#define GUCEF_ANIMATION_CIKRIGDEFINITION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CIDATANODESERIALIZABLE_H
#include "gucefCORE_CIDataNodeSerializable.h"
#define GUCEF_CORE_CIDATANODESERIALIZABLE_H
#endif /* GUCEF_CORE_CIDATANODESERIALIZABLE_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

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

/**
 *  An IK rig: the skeleton an IK setup was made for (a copy of its bones with their reference transforms in model
 *  space), the goals that drive bones, the retarget chains (named runs of bones, the units a retargeter maps from a
 *  source rig onto a target rig) and the solvers that turn goals into bone rotations.
 *
 *  The rig names bones; it binds to any CSkeletonDefinition by bone name (MapToSkeleton()). Bones the skeleton lacks
 *  are left out and reported, so one rig serves every skeleton that has the bones it uses.
 *
 *  Stand-alone DataNode form ".ikrig.json" (see CAnimationJsonCodec::IkRigFileExtension):
 *  - "skeleton": { "bones": [ { "name", "parent" (an index into this list, below the own index, -1 for a root),
 *    "refGlobal" (position, rotation, scale in model space) } ] }
 *  - "retargetRoot": the bone name of the root of the retarget;
 *  - "chains": [ { "name", "start", "end", "goal" (a goal name, empty for none) } ], end below or equal to start;
 *  - "goals": [ { "name", "bone" } ];
 *  - "solvers": [ { "type", "enabled", settings of the type } ]; the solver of type "fullBodyIK" is described at
 *    CFullBodyIkSolver. Other types are kept as they are.
 *  Units and axes are those of the model the rig is used with (the importer converts them).
 *
 *  Not thread safe for modification; a const rig may be read from any thread.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CIkRigDefinition : public CORE::CIDataNodeSerializable
{
    public:

    struct GUCEF_ANIMATION_PUBLIC_CPP SBone
    {
        CORE::CString name;                         /**< unique within the rig */
        Int32 parent;                               /**< index in the bone list, below the own index; -1 for a root */
        MATH::TFloat32Transform3D refGlobal;        /**< reference transform in model space */

        SBone( void );
    };

    struct GUCEF_ANIMATION_PUBLIC_CPP SChain
    {
        CORE::CString name;                         /**< unique within the rig */
        CORE::CString start;                        /**< bone name: the first bone of the chain */
        CORE::CString end;                          /**< bone name: the last bone, below or equal to the start */
        CORE::CString goal;                         /**< goal name that drives the end of the chain, empty for none */
    };

    struct GUCEF_ANIMATION_PUBLIC_CPP SGoal
    {
        CORE::CString name;                         /**< unique within the rig */
        CORE::CString bone;                         /**< bone name: the bone the goal drives */
    };

    typedef GUCEF::vector< SBone > TBoneVector;
    typedef GUCEF::vector< SChain > TChainVector;
    typedef GUCEF::vector< SGoal > TGoalVector;
    typedef GUCEF::vector< CORE::CDataNode > TSolverVector;     /**< each: "type", "enabled" and the settings of the type */
    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;

    /** The value of the format member of the stand-alone DataNode form */
    static const char* const FormatName;        /**< "ikrig" */
    static const UInt32 FormatVersion = 1;

    /** The value of the member "type" of the fullBodyIK solver */
    static const char* const FullBodyIkSolverType;

    TBoneVector bones;
    CORE::CString retargetRoot;
    TChainVector chains;
    TGoalVector goals;
    TSolverVector solvers;

    CIkRigDefinition( void );
    CIkRigDefinition( const CIkRigDefinition& src );
    virtual ~CIkRigDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CIkRigDefinition& operator=( const CIkRigDefinition& src );

    /** The index of the bone with this name in 'bones', -1 for none. Linear, not for the hot path */
    Int32 FindBone( const CORE::CString& name ) const;

    /** NULL when there is no chain or goal of that name */
    const SChain* FindChain( const CORE::CString& name ) const;
    const SGoal* FindGoal( const CORE::CString& name ) const;

    /** Whether 'bone' is 'ancestor' or below it; false for an index out of range */
    bool IsBoneBelowOrEqual( Int32 bone, Int32 ancestor ) const;

    /**
     *  The bone indices of a chain in order from start to end. False, 'indices' empty, when the start or end is not a
     *  bone of the rig or the end is not below or equal to the start.
     */
    bool GetChainBones( const SChain& chain, TUInt32Vector& indices ) const;

    /** Whether a solver is enabled: its member "enabled", true when it has none */
    static bool IsSolverEnabled( const CORE::CDataNode& solver );

    /**
     *  Every bone name is non-empty and unique, parents are valid and below their bone, the retarget root is empty or a
     *  bone, every chain has a unique name and a start and end bone with the end below or equal to the start, a chain
     *  goal is empty or a goal, every goal has a unique name and a bone, every solver has a type. The first
     *  problem is given in 'problem'.
     */
    bool Validate( CORE::CString& problem ) const;

    /**
     *  Binds the bones of the rig to a skeleton by bone name. 'skeletonIndices' gets one entry per rig bone: the index in
     *  the skeleton, -1 for a bone the skeleton lacks. Those bones are named in 'problems', one line each. Returns false
     *  when any is missing. Allocates; not for the hot path.
     */
    bool MapToSkeleton( const CSkeletonDefinition& skeleton, TInt32Vector& skeletonIndices, CORE::CString::StringVector& problems ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/** A shared, immutable IK rig */
typedef CORE::CTSharedPtr< const CIkRigDefinition, MT::CMutex > TIkRigDefinitionPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CIKRIGDEFINITION_H ? */
