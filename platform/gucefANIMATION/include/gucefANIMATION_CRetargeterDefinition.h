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

#ifndef GUCEF_ANIMATION_CRETARGETERDEFINITION_H
#define GUCEF_ANIMATION_CRETARGETERDEFINITION_H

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

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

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

/**
 *  What a retargeter does: it maps the animation of a source IK rig onto a target IK rig, as a list of operations that
 *  run in order on every frame (the form of the Unreal retargeter operation stack).
 *
 *  - sourceIkRig / targetIkRig: the paths of the IK rigs (CIkRigDefinition) in the virtual file system, empty when the
 *    rigs are handed to the processor directly;
 *  - sourcePose / targetPose: the retarget poses, the reference poses the retargeting works from: a name, an offset of
 *    the root translation (in the model space of that rig) and per bone name the rotation that is applied on top of the
 *    reference local rotation;
 *  - chainMap: which source chain drives which target chain (names of the chains of the two rigs);
 *  - ops: the operations in the order they run. An operation has a type, a name (unique when not empty), the name of
 *    the operation it belongs to (parent, may be empty), whether it is enabled and its settings, a DataNode object
 *    whose members depend on the type and which is kept as it is. The known types (the TypeXxx constants) are
 *    pelvisMotion, fkChains, ikChains, runIkRig, pinBones, alignPoleVector, speedPlanting and strideWarping; a type that is
 *    not known is kept and written back, a processor skips it.
 *
 *  Stand-alone DataNode form ".retargeter.json" (see CAnimationJsonCodec::RetargeterFileExtension): format
 *  "retargeter", version, sourceIkRig, targetIkRig, sourcePose and targetPose (name, rootTranslationOffset,
 *  boneRotationOffsets: an object of bone name to rotation), chainMap (an array of source and target) and ops (an array
 *  of type, name, parent, enabled, settings).
 *
 *  Not thread safe for modification; a const definition may be read from any thread.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRetargeterDefinition : public CORE::CIDataNodeSerializable
{
    public:

    struct GUCEF_ANIMATION_PUBLIC_CPP SPose
    {
        CORE::CString name;                                                     /**< for example "Default Pose" */
        MATH::TFloat32Vector3D rootTranslationOffset;
        GUCEF::map< CORE::CString, MATH::TFloat32Quaternion > boneRotationOffsets;   /**< by bone name */

        SPose( void );
    };

    struct GUCEF_ANIMATION_PUBLIC_CPP SChainPair
    {
        CORE::CString source;                       /**< the name of a chain of the source rig */
        CORE::CString target;                       /**< the name of a chain of the target rig, unique in the map */
    };

    struct GUCEF_ANIMATION_PUBLIC_CPP SOp
    {
        CORE::CString type;
        CORE::CString name;
        CORE::CString parent;                       /**< the name of the operation this one belongs to, empty for none */
        bool enabled;
        CORE::CDataNode settings;                   /**< the members of the type; an object node */

        SOp( void );
    };

    typedef GUCEF::vector< SChainPair > TChainPairVector;
    typedef GUCEF::vector< SOp > TOpVector;

    /** The value of the format member of the stand-alone DataNode form */
    static const char* const FormatName;        /**< "retargeter" */
    static const UInt32 FormatVersion = 1;

    static const char* const TypePelvisMotion;      /**< "pelvisMotion" */
    static const char* const TypeFkChains;          /**< "fkChains" */
    static const char* const TypeIkChains;          /**< "ikChains" */
    static const char* const TypeRunIkRig;          /**< "runIkRig" */
    static const char* const TypePinBones;          /**< "pinBones" */
    static const char* const TypeAlignPoleVector;   /**< "alignPoleVector" */
    static const char* const TypeSpeedPlanting;     /**< "speedPlanting" */
    static const char* const TypeStrideWarping;     /**< "strideWarping" */

    CORE::CString sourceIkRig;
    CORE::CString targetIkRig;
    SPose sourcePose;
    SPose targetPose;
    TChainPairVector chainMap;
    TOpVector ops;

    CRetargeterDefinition( void );
    CRetargeterDefinition( const CRetargeterDefinition& src );
    virtual ~CRetargeterDefinition() GUCEF_VIRTUAL_OVERRIDE;
    CRetargeterDefinition& operator=( const CRetargeterDefinition& src );

    /** NULL when there is no operation of that name */
    const SOp* FindOp( const CORE::CString& name ) const;

    /** The target chain is mapped from this source chain; NULL when the target chain has no source */
    const SChainPair* FindChainPairForTarget( const CORE::CString& targetChain ) const;

    /** Whether the type is one of the known operation types */
    static bool IsKnownOpType( const CORE::CString& type );

    /**
     *  Every chain pair names a source and a target and no target is mapped twice; every operation has a type, a name that
     *  is empty or unique and a parent that is empty or the name of another operation; rotation offsets are finite.
     *  The first problem is given in 'problem'.
     */
    bool Validate( CORE::CString& problem ) const;

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/** A shared, immutable retargeter */
typedef CORE::CTSharedPtr< const CRetargeterDefinition, MT::CMutex > TRetargeterDefinitionPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRETARGETERDEFINITION_H ? */
