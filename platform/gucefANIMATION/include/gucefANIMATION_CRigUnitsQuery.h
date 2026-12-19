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

#ifndef GUCEF_ANIMATION_CRIGUNITSQUERY_H
#define GUCEF_ANIMATION_CRIGUNITSQUERY_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_CIRIGUNIT_H
#include "gucefANIMATION_CIRigUnit.h"
#define GUCEF_ANIMATION_CIRIGUNIT_H
#endif /* GUCEF_ANIMATION_CIRIGUNIT_H ? */

#ifndef GUCEF_ANIMATION_CRIGUNITPINS_H
#include "gucefANIMATION_CRigUnitPins.h"
#define GUCEF_ANIMATION_CRIGUNITPINS_H
#endif /* GUCEF_ANIMATION_CRIGUNITPINS_H ? */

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
 *  The units that ask questions of the world and of the skeleton:
 *  - SphereTraceByTraceChannel (Start, End, Radius; outputs bHit, HitDistance, HitLocation, HitNormal): traces against
 *    the ground of CRigProgramInstance::GetGroundProbe(), which casts straight down: the sphere is the ray from Start
 *    down over the vertical distance to End plus the radius. HitLocation is the point on the ground, HitDistance the
 *    distance from Start to it. Without a probe nothing is hit. The trace channel is not used;
 *  - CollectionChildrenArray (Parent, bIncludeParent, bRecursive, the literal NameFilter; output Items): the items (bones,
 *    nulls and controls) below the parent in ascending order, all of them or only the direct children, whose name holds the filter text
 *    (not case sensitive); bIncludeParent defaults to true and bRecursive to true.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigUnitsQuery : public CIRigUnit
{
    public:

    CRigUnitsQuery( void );

    virtual ~CRigUnitsQuery() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Bind( const CRigProgramDefinition::SNode& node, CRigProgramInstance& program, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Execute( CRigProgramInstance& program ) GUCEF_ANIMATION_REALTIME_CONTEXT GUCEF_VIRTUAL_OVERRIDE;

    /** Adds the names of all the units of this class */
    static void GetUnitNames( CORE::CString::StringVector& names );

    private:

    CRigUnitsQuery( const CRigUnitsQuery& src );              /**< not implemented */
    CRigUnitsQuery& operator=( const CRigUnitsQuery& src );   /**< not implemented */

    private:

    typedef GUCEF::vector< CORE::CString > TStringVector;
    typedef GUCEF::vector< UInt8 > TByteVector;

    CRigUnitPins m_pins;
    Int32 m_op;
    TStringVector m_boneNames;
    TByteVector m_inTree;
    CORE::CString m_filter;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGUNITSQUERY_H ? */
