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

#ifndef GUCEF_ANIMATION_CLOOKATMODIFIER_H
#define GUCEF_ANIMATION_CLOOKATMODIFIER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIPOSEMODIFIER_H
#include "gucefANIMATION_CIPoseModifier.h"
#define GUCEF_ANIMATION_CIPOSEMODIFIER_H
#endif /* GUCEF_ANIMATION_CIPOSEMODIFIER_H ? */

#ifndef GUCEF_ANIMATION_CPROCEDURALSETUP_H
#include "gucefANIMATION_CProceduralSetup.h"
#define GUCEF_ANIMATION_CPROCEDURALSETUP_H
#endif /* GUCEF_ANIMATION_CPROCEDURALSETUP_H ? */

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
 *  Modifier type "lookAt": turns a chain from the spine to the head so the last bone
 *  faces a target. Settings:
 *  - "target": a vector3 parameter with the point to look at in model space (required);
 *  - "chain": the bones from the base to the head, by bone name or role (a chain role adds all its bones); each an
 *    ancestor of the next (required);
 *  - "weights": per bone of the chain its share of the turn (default equal shares);
 *  - "forward": the direction the last bone faces in the bind pose, in model space (default [0, 0, 1]);
 *  - "maxAngle": degrees between the facing and the target up to which the modifier works fully (default 100);
 *    "fadeAngle": degrees beyond that over which it fades out (default 30);
 *  - "maxBoneAngle": the largest turn of one bone in degrees (default 60);
 *  - "smoothTime": seconds in which the target is followed (SmoothDamp), 0 to follow at once (default 0); a
 *    smoothed modifier is stateful.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CLookAtModifier : public CIPoseModifier
{
    public:

    static const char* const TypeName;

    CLookAtModifier( void );

    virtual ~CLookAtModifier() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool BindParameters( const CAnimationParameterBlock& parameters, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CSkeletonDefinition& skeleton, const CRigMapping* mapping, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Reset( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Update( Float32 dt, const CAnimationParameterBlock& parameters ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual void Apply( CPose& local, CModelSpacePose& model, Float32 weight ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsStateful( void ) const GUCEF_VIRTUAL_OVERRIDE;


    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CLookAtModifier( const CLookAtModifier& src );              /**< not implemented */
    CLookAtModifier& operator=( const CLookAtModifier& src );   /**< not implemented */

    private:

    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< Float32 > TFloat32Vector;

    const CSkeletonDefinition* m_skeleton;
    CORE::CString m_targetName;
    CORE::CString::StringVector m_chainNames;
    TFloat32Vector m_weightSettings;
    MATH::TFloat32Vector3D m_forward;
    Float32 m_maxAngle;
    Float32 m_fadeAngle;
    Float32 m_maxBoneAngle;
    Float32 m_smoothTime;
    TUInt32Vector m_chain;
    TFloat32Vector m_weights;
    TUInt32Vector m_path;               /**< every bone from the base to the head, parents first */
    TUInt32Vector m_pathIndex;          /**< per chain bone its place in the path */
    MATH::TFloat32Vector3D m_aimLocal;  /**< the facing in the frame of the last bone */
    UInt32 m_targetParameter;
    MATH::TFloat32Vector3D m_target;
    MATH::TFloat32Vector3D m_smoothed;
    MATH::TFloat32Vector3D m_smoothVelocity;
    bool m_hasSmoothed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CLOOKATMODIFIER_H ? */
