/*
 *  animpluginOGRE: GUCEF plugin joining gucefANIMATION and Ogre 1.x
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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H
#include "gucefANIMATION_CSkeletonDefinitionBuilder.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITIONBUILDER_H ? */

#ifndef GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#include "animpluginOGRE_OgreMathFunctions.h"
#define GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H
#endif /* GUCEF_ANIMPLUGIN_OGRE_OGREMATHFUNCTIONS_H ? */

#include "animpluginOGRE_COgreSkeletonImporter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
COgreSkeletonImporter::Import( const OgreV1Names::TOgreV1Skeleton& skeleton ,
                               ANIMATION::CSkeletonDefinition& out     ,
                               TUInt32Vector* handleToBone             ,
                               CORE::CString* error                    )
{GUCEF_TRACE;

    const UInt32 boneCount = (UInt32) skeleton.getNumBones();
    if ( 0 == boneCount )
    {
        if ( GUCEF_NULL != error )
            *error = "the skeleton \"" + CORE::CString( skeleton.getName() ) + "\" has no bones";
        return false;
    }

    ANIMATION::CSkeletonDefinitionBuilder builder;
    builder.SetId( skeleton.getName() );
    for ( UInt32 handle=0; handle<boneCount; ++handle )
    {
        const OgreV1Names::TOgreV1Bone* bone = skeleton.getBone( (unsigned short) handle );
        const OgreV1Names::TOgreV1Node* parentNode = bone->getParent();
        const OgreV1Names::TOgreV1Bone* parent = static_cast< const OgreV1Names::TOgreV1Bone* >( parentNode );
        const Int32 parentHandle = GUCEF_NULL != parent ? (Int32) parent->getHandle() : -1;
        builder.AddBone( bone->getName(), parentHandle, ToMathTransform( bone->getInitialPosition(), bone->getInitialOrientation(), bone->getInitialScale() ) );

        // the binding pose keeps the inverse of the model space bind transform: position -p, orientation q^-1, scale 1/s
        const Ogre::Vector3& inversePosition = bone->_getBindingPoseInversePosition();
        const Ogre::Quaternion& inverseOrientation = bone->_getBindingPoseInverseOrientation();
        const Ogre::Vector3& inverseScale = bone->_getBindingPoseInverseScale();
        if ( 0.0f != inverseScale.x && 0.0f != inverseScale.y && 0.0f != inverseScale.z )
        {
            MATH::TFloat32Transform3D modelBind;
            modelBind.position = MATH::TFloat32Transform3D::TPositionVector( (Float32) -inversePosition.x, (Float32) -inversePosition.y, (Float32) -inversePosition.z );
            modelBind.rotation = ToMathQuaternion( inverseOrientation.Inverse() );
            modelBind.scale = MATH::TFloat32Vector3D( 1.0f / (Float32) inverseScale.x, 1.0f / (Float32) inverseScale.y, 1.0f / (Float32) inverseScale.z );
            MATH::TFloat32Matrix4D inverseBind;
            if ( modelBind.ToMatrix().TryInverse( inverseBind, 0.0f ) )
                builder.SetInverseBind( handle, inverseBind );
        }
    }

    TUInt32Vector oldToNew;
    ANIMATION::CSkeletonDefinitionBuilder::SBuildReport report;
    if ( !builder.Build( out, oldToNew, &report ) )
    {
        if ( GUCEF_NULL != error )
            *error = "the skeleton \"" + CORE::CString( skeleton.getName() ) + "\" cannot be a definition: " + report.error;
        return false;
    }
    if ( !report.inverseBindMismatches.empty() )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreSkeletonImporter: the binding pose of " << report.inverseBindMismatches.size()
            << " bones of the skeleton \"" << skeleton.getName() << "\" differs from their initial state; the binding pose is kept as their inverse bind" );
    }
    if ( GUCEF_NULL != handleToBone )
        handleToBone->swap( oldToNew );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GUCEF_ANIMPLUGINOGRE_LINE_NAMESPACE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
