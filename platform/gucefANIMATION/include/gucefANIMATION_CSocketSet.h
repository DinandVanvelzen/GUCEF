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

#ifndef GUCEF_ANIMATION_CSOCKETSET_H
#define GUCEF_ANIMATION_CSOCKETSET_H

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
class CRigMapping;
class CModelSpacePose;

/**
 *  Named attachment points of a model ("sockets"): where effects, props and projectiles attach, such as "hand_r" or
 *  "overhead". A socket hangs below a bone, named directly or as a role of a rig profile (so one socket set serves
 *  every rig mapped to that profile), or below the model origin when it names neither (unrigged models, the ground
 *  point of a character). Its offset is in the space of that bone, or of the model for the origin.
 *
 *  A socket set becomes bone indices of one skeleton with Resolve(); GetModelTransform() then gives the model-space
 *  transform of a resolved socket for a pose, without a renderer. The stand-alone DataNode form is ".sockets.json"
 *  (see CAnimationJsonCodec::SocketSetFileExtension); the offset is written in the DataNode form of
 *  MATH::TFloat32Transform3D (position, rotation, scale) and read tolerantly: a missing member is the identity's.
 *  Not thread safe for modification; a const set may be read from any thread.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CSocketSet : public CORE::CIDataNodeSerializable
{
    public:

    struct GUCEF_ANIMATION_PUBLIC_CPP SSocket
    {
        CORE::CString name;                     /**< unique within the set */
        CORE::CString bone;                     /**< a bone name; at most one of bone and role is set */
        CORE::CString role;                     /**< a role of the rig profile of the set (or of profileId) */
        CORE::CString profileId;                /**< overrides the profile of the set for this socket when set */
        MATH::TFloat32Transform3D offset;       /**< relative to the bone, or to the model origin */
        bool scaleByBounds;                     /**< the offset translation is in units of the model's bounding radius */

        SSocket( void );
        bool IsOnOrigin( void ) const;          /**< neither bone nor role */
    };
    typedef GUCEF::vector< SSocket > TSocketVector;

    /** A socket bound to one skeleton */
    struct GUCEF_ANIMATION_PUBLIC_CPP SResolvedSocket
    {
        CORE::CString name;
        Int32 boneIndex;                        /**< -1: the model origin */
        MATH::TFloat32Transform3D offset;       /**< with scaleByBounds already applied */

        SResolvedSocket( void );
    };
    typedef GUCEF::vector< SResolvedSocket > TResolvedSocketVector;

    /** The value of the format member of the stand-alone DataNode form */
    static const char* const FormatName;
    static const UInt32 FormatVersion = 1;

    /** Names of the built-in humanoid sockets (CreateHumanoidDefaults) */
    static const char* const HandLeft;          /**< "hand_l": LeftHand, a little past the palm */
    static const char* const HandRight;         /**< "hand_r": RightHand */
    static const char* const Head;              /**< "head": Head */
    static const char* const Overhead;          /**< "overhead": above Head, for status icons */
    static const char* const Chest;             /**< "chest": Chest */
    static const char* const Root;              /**< "root": Hips */
    static const char* const Feet;              /**< "feet": the model origin, the ground point */

    CORE::CString id;
    CORE::CString profileId;                    /**< the rig profile the roles belong to, such as "humanoid" */
    TSocketVector sockets;

    CSocketSet( void );
    CSocketSet( const CSocketSet& src );
    virtual ~CSocketSet() GUCEF_VIRTUAL_OVERRIDE;
    CSocketSet& operator=( const CSocketSet& src );

    /** Adds or replaces the socket of the same name */
    void SetSocket( const SSocket& socket );

    bool RemoveSocket( const CORE::CString& name );

    /** NULL when there is no socket of that name */
    const SSocket* FindSocket( const CORE::CString& name ) const;

    /** Every socket has a unique, non-empty name and at most one of bone and role */
    bool Validate( CORE::CString& problem ) const;

    /**
     *  Binds the sockets to a skeleton. Bones are looked up by name; roles through 'mapping' (GetBonesOfRole, the first
     *  bone of a chain role). 'boundingRadius' scales the sockets with scaleByBounds. Sockets that cannot be bound
     *  are left out and named in 'problems' (when given); returns false when any was left out.
     *  Allocates; not for the hot path.
     */
    bool Resolve( const CSkeletonDefinition& skeleton  ,
                  const CRigMapping* mapping           ,
                  Float32 boundingRadius               ,
                  TResolvedSocketVector& resolved      ,
                  CORE::CString* problems = GUCEF_NULL ) const;

    /** The model-space transform of a resolved socket for a model-space pose of the skeleton it was resolved with */
    static MATH::TFloat32Transform3D GetModelTransform( const CModelSpacePose& modelPose ,
                                                        const SResolvedSocket& socket    ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Fills 'set' with the built-in humanoid sockets (profile "humanoid"), replacing what it had */
    static void CreateHumanoidDefaults( CSocketSet& set );

    virtual bool Serialize( CORE::CDataNode& domRootNode                        ,
                            const CORE::CDataNodeSerializableSettings& settings ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Deserialize( const CORE::CDataNode& domRootNode                  ,
                              const CORE::CDataNodeSerializableSettings& settings ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CICloneable* Clone( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/** A shared, immutable socket set */
typedef CORE::CTSharedPtr< const CSocketSet, MT::CMutex > TSocketSetPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CSOCKETSET_H ? */
