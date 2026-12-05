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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MATH_BATCHFUNCTIONS_H
#include "gucefMATH_BatchFunctions.h"
#define GUCEF_MATH_BATCHFUNCTIONS_H
#endif /* GUCEF_MATH_BATCHFUNCTIONS_H ? */

#ifndef GUCEF_MATH_CMATHGLOBAL_H
#include "gucefMATH_CMathGlobal.h"
#define GUCEF_MATH_CMATHGLOBAL_H
#endif /* GUCEF_MATH_CMATHGLOBAL_H ? */

#ifndef GUCEF_ANIMATION_CSKELETONDEFINITION_H
#include "gucefANIMATION_CSkeletonDefinition.h"
#define GUCEF_ANIMATION_CSKELETONDEFINITION_H
#endif /* GUCEF_ANIMATION_CSKELETONDEFINITION_H ? */

#include "gucefANIMATION_CSkinningPalette.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSkinningPalette::CSkinningPalette( void )
    : m_inverseBinds()
    , m_palette()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSkinningPalette::Bind( const CSkeletonDefinition& skeleton )
{GUCEF_TRACE;

    // the batch functions are realtime-safe only once the math global and its dispatch table exist
    MATH::CMathGlobal::Instance();

    const UInt32 count = skeleton.GetBoneCount();
    m_inverseBinds.clear();
    m_inverseBinds.reserve( count );
    for ( UInt32 i=0; i<count; ++i )
        m_inverseBinds.push_back( skeleton.GetBone( i ).inverseBind );
    m_palette.assign( count, MATH::TFloat32Matrix4D::Identity() );
}

/*-------------------------------------------------------------------------*/

UInt32
CSkinningPalette::GetBoneCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return static_cast< UInt32 >( m_palette.size() );
}

/*-------------------------------------------------------------------------*/

bool
CSkinningPalette::Compute( const CModelSpacePose& modelPose ) GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = GetBoneCount();
    if ( modelPose.GetBoneCount() != count )
        return false;
    if ( 0 == count )
        return true;

    MATH::TFloat32Matrix4D* palette = &m_palette[ 0 ];
    MATH::QuaternionsToMatrices( modelPose.GetRotations(), palette, count, MATH::MATHBATCH_REALTIME );

    // T R S: the rotation columns scaled by the scale, the translation in the last column
    const MATH::TFloat32Vector4D* translations = modelPose.GetTranslations();
    const MATH::TFloat32Vector4D* scales = modelPose.GetScales();
    for ( UInt32 i=0; i<count; ++i )
    {
        MATH::TFloat32Matrix4D& m = palette[ i ];
        const MATH::TFloat32Vector4D& s = scales[ i ];
        const MATH::TFloat32Vector4D& t = translations[ i ];
        for ( UInt32 row=0; row<3; ++row )
        {
            m( row, 0 ) *= s.x;
            m( row, 1 ) *= s.y;
            m( row, 2 ) *= s.z;
        }
        m( 0, 3 ) = t.x;
        m( 1, 3 ) = t.y;
        m( 2, 3 ) = t.z;
    }

    MATH::MultiplyMatrices( palette, &m_inverseBinds[ 0 ], palette, count, MATH::MATHBATCH_REALTIME );
    return true;
}

/*-------------------------------------------------------------------------*/

const MATH::TFloat32Matrix4D*
CSkinningPalette::GetMatrices( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    return m_palette.empty() ? GUCEF_NULL : &m_palette[ 0 ];
}

/*-------------------------------------------------------------------------*/

void
CSkinningPalette::CopyTo3x4Rows( Float32* out ) const GUCEF_ANIMATION_REALTIME_CONTEXT
{
    const UInt32 count = GetBoneCount();
    for ( UInt32 i=0; i<count; ++i )
    {
        const MATH::TFloat32Matrix4D& m = m_palette[ i ];
        for ( UInt32 row=0; row<3; ++row )
            for ( UInt32 column=0; column<4; ++column )
                *out++ = m( row, column );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
