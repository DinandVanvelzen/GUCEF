/*
 *  gucefANIMATION_TestApp: GUCEF test application for the Animation module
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

#ifndef GUCEF_ANIMATION_TESTAPP_TESTRIGSUPPORT_H
#define GUCEF_ANIMATION_TESTAPP_TESTRIGSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ANIMATION_H
#include "gucefANIMATION.h"
#define GUCEF_ANIMATION_H
#endif /* GUCEF_ANIMATION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Builds a synthetic skeleton bone by bone, parents by name */
class CTestRig
{
    public:

    CTestRig( void );

    /** 'parent' is a bone added before, empty for a root */
    void Add( const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& parent = GUCEF::CORE::CString::Empty, const char* roleHint = "" );

    /** Adds a bone with its joint at 'position' and its frame turned by 'rotation', both in model space */
    void AddAt( const GUCEF::CORE::CString& name                  ,
                const GUCEF::CORE::CString& parent                ,
                const GUCEF::MATH::TFloat32Vector3D& position     ,
                const GUCEF::MATH::TFloat32Quaternion& rotation   ,
                const char* roleHint = ""                         );

    bool Build( GUCEF::ANIMATION::CSkeletonDefinition& skeleton, const char* id = "test/rig" );

    private:

    typedef GUCEF::map< GUCEF::CORE::CString, GUCEF::Int32 > TIndexMap;
    typedef GUCEF::map< GUCEF::CORE::CString, GUCEF::MATH::TFloat32Transform3D > TTransformMap;

    void AddLocal( const GUCEF::CORE::CString& name, const GUCEF::CORE::CString& parent, const GUCEF::MATH::TFloat32Transform3D& local, const char* roleHint );

    GUCEF::ANIMATION::CSkeletonDefinitionBuilder m_builder;
    TIndexMap m_index;
    TTransformMap m_model;
};

/*-------------------------------------------------------------------------*/

enum ETestNaming
{
    TESTNAMING_UNITY = 0    ,
    TESTNAMING_UNREAL4      ,
    TESTNAMING_UNREAL5      ,
    TESTNAMING_MIXAMO       ,
    TESTNAMING_BLENDER      ,
    TESTNAMING_RIGIFY       ,
    TESTNAMING_SYNTY        ,
    TESTNAMING_GODOT        ,
    TESTNAMING_BIPED        ,
    TESTNAMING_COUNT
};

typedef GUCEF::map< GUCEF::CORE::CString, GUCEF::CORE::CString > TTestRoleMap;

/**
 *  Adds a humanoid in the names of a convention to the rig, with the extra bones such rigs have.
 *
 *  @param expected     receives role id to bone name of every role the convention has a bone for
 *  @param withLegs     false leaves the legs out
 */
void
AddTestHumanoid( CTestRig& rig, ETestNaming naming, TTestRoleMap& expected, bool withLegs = true );

/** The id of the alias table of a convention, empty for the biped names that no table lists */
const char*
TestNamingFamily( ETestNaming naming );

/** Adds 'count' bones "<prefix><nn>" as a chain below 'parent'; 'names' receives them */
void
AddTestChain( CTestRig& rig, const char* prefix, GUCEF::UInt32 count, const GUCEF::CORE::CString& parent, GUCEF::CORE::CString::StringVector& names );

/*-------------------------------------------------------------------------*/

/** How AddTestBody() shapes a body with joints in place: metres, +Y up, +Z forward, +X left */
struct STestBodyOptions
{
    bool generic;                   /**< names "Bone_000" in the order of adding, else the role ids */
    bool legs;
    bool fingers;
    GUCEF::UInt32 tail;             /**< bones of a tail below the hips that bends down and back, 0 for none */
    GUCEF::Float32 armDrop;         /**< degrees the arms hang below the horizontal (A-pose) */
    GUCEF::Float32 handRoll;        /**< degrees the hands are turned about the arm */
    GUCEF::Float32 noise;           /**< the largest displacement of a joint, share of the height */
    GUCEF::UInt32 seed;             /**< of the noise and of the frames */
    bool turnedFrames;              /**< every bone gets another bind rotation */
    bool mislabelArms;              /**< with role ids: the arms carry the names of the other side */
    bool facingBack;                /**< the body faces -Z, its left side at -X */
    const TTestRoleMap* hints;      /**< role id to role hint of the bone, may be NULL */

    STestBodyOptions( void );
};

/**
 *  Adds a humanoid with its joints in place: hips at 1 m, a spine of three, neck, head with an end joint, jaw and eyes,
 *  shoulders, arms, hands with five fingers of three bones and a tip, legs with feet, toes and toe tips.
 *
 *  @param expected     receives role id to bone name of every role the body has a bone for
 *  @param tailBones    receives the bones of the tail, may be NULL
 */
void
AddTestBody( CTestRig& rig, const STestBodyOptions& options, TTestRoleMap& expected, GUCEF::CORE::CString::StringVector* tailBones = GUCEF_NULL );

/** A quadruped with generic names and its joints in place; 'expected' receives role id to bone, chains as "<role>#<n>" */
void
AddTestQuadrupedBody( CTestRig& rig, TTestRoleMap& expected );

/** A bird with generic names and its joints in place; 'expected' as for AddTestQuadrupedBody() */
void
AddTestBirdBody( CTestRig& rig, TTestRoleMap& expected );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_TESTAPP_TESTRIGSUPPORT_H ? */
