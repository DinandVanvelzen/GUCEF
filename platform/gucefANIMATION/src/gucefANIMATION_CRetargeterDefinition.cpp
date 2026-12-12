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

#ifndef GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#include "gucefANIMATION_DataNodeFunctions.h"
#define GUCEF_ANIMATION_DATANODEFUNCTIONS_H
#endif /* GUCEF_ANIMATION_DATANODEFUNCTIONS_H ? */

#include "gucefANIMATION_CRetargeterDefinition.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* const CRetargeterDefinition::FormatName = "retargeter";
const UInt32 CRetargeterDefinition::FormatVersion;

const char* const CRetargeterDefinition::TypePelvisMotion = "pelvisMotion";
const char* const CRetargeterDefinition::TypeFkChains = "fkChains";
const char* const CRetargeterDefinition::TypeIkChains = "ikChains";
const char* const CRetargeterDefinition::TypeRunIkRig = "runIkRig";
const char* const CRetargeterDefinition::TypePinBones = "pinBones";
const char* const CRetargeterDefinition::TypeAlignPoleVector = "alignPoleVector";
const char* const CRetargeterDefinition::TypeSpeedPlanting = "speedPlanting";
const char* const CRetargeterDefinition::TypeStrideWarping = "strideWarping";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
WritePose( CORE::CDataNode& parent, const char* name, const CRetargeterDefinition::SPose& pose, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CORE::CDataNode* poseNode = parent.AddChild( name, GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == poseNode || !poseNode->SetAttribute( "name", pose.name ) )
        return false;
    CORE::CDataNode* offsetNode = poseNode->AddChild( "rootTranslationOffset", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == offsetNode || !pose.rootTranslationOffset.Serialize( *offsetNode, settings ) )
        return false;
    CORE::CDataNode* rotationsNode = poseNode->AddChild( "boneRotationOffsets", GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL == rotationsNode )
        return false;
    GUCEF::map< CORE::CString, MATH::TFloat32Quaternion >::const_iterator i = pose.boneRotationOffsets.begin();
    while ( i != pose.boneRotationOffsets.end() )
    {
        CORE::CDataNode* rotationNode = rotationsNode->AddChild( (*i).first, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == rotationNode || !(*i).second.Serialize( *rotationNode, settings ) )
            return false;
        ++i;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
ReadPose( const CORE::CDataNode& parent, const char* name, CRetargeterDefinition::SPose& pose, const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    CRetargeterDefinition::SPose parsed;
    const CORE::CDataNode* poseNode = parent.FindChild( name );
    if ( GUCEF_NULL == poseNode )
    {
        pose = parsed;
        return true;
    }
    parsed.name = ReadStringMember( *poseNode, "name" );
    const CORE::CDataNode* offsetNode = poseNode->FindChild( "rootTranslationOffset" );
    if ( GUCEF_NULL != offsetNode && !parsed.rootTranslationOffset.Deserialize( *offsetNode, settings ) )
        return false;
    const CORE::CDataNode* rotationsNode = poseNode->FindChild( "boneRotationOffsets" );
    if ( GUCEF_NULL != rotationsNode )
    {
        CORE::CDataNode::const_iterator i = rotationsNode->ConstBegin();
        while ( i != rotationsNode->ConstEnd() )
        {
            MATH::TFloat32Quaternion rotation;
            if ( !rotation.Deserialize( *(*i), settings ) )
                return false;
            parsed.boneRotationOffsets[ (*i)->GetName() ] = rotation;
            ++i;
        }
    }
    pose = parsed;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRetargeterDefinition::SPose::SPose( void )
    : name()
    , rootTranslationOffset()
    , boneRotationOffsets()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRetargeterDefinition::SOp::SOp( void )
    : type()
    , name()
    , parent()
    , enabled( true )
    , settings( CORE::CString( "settings" ), GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRetargeterDefinition::CRetargeterDefinition( void )
    : CORE::CIDataNodeSerializable()
    , sourceIkRig()
    , targetIkRig()
    , sourcePose()
    , targetPose()
    , chainMap()
    , ops()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRetargeterDefinition::CRetargeterDefinition( const CRetargeterDefinition& src )
    : CORE::CIDataNodeSerializable( src )
    , sourceIkRig( src.sourceIkRig )
    , targetIkRig( src.targetIkRig )
    , sourcePose( src.sourcePose )
    , targetPose( src.targetPose )
    , chainMap( src.chainMap )
    , ops( src.ops )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRetargeterDefinition::~CRetargeterDefinition()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRetargeterDefinition&
CRetargeterDefinition::operator=( const CRetargeterDefinition& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        CORE::CIDataNodeSerializable::operator=( src );
        sourceIkRig = src.sourceIkRig;
        targetIkRig = src.targetIkRig;
        sourcePose = src.sourcePose;
        targetPose = src.targetPose;
        chainMap = src.chainMap;
        ops = src.ops;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

const CRetargeterDefinition::SOp*
CRetargeterDefinition::FindOp( const CORE::CString& name ) const
{GUCEF_TRACE;

    if ( name.IsNULLOrEmpty() )
        return GUCEF_NULL;
    for ( size_t i=0; i<ops.size(); ++i )
    {
        if ( ops[ i ].name == name )
            return &ops[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CRetargeterDefinition::SChainPair*
CRetargeterDefinition::FindChainPairForTarget( const CORE::CString& targetChain ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<chainMap.size(); ++i )
    {
        if ( chainMap[ i ].target == targetChain )
            return &chainMap[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CRetargeterDefinition::IsKnownOpType( const CORE::CString& type )
{GUCEF_TRACE;

    return type == TypePelvisMotion || type == TypeFkChains || type == TypeIkChains || type == TypeRunIkRig ||
           type == TypePinBones || type == TypeAlignPoleVector || type == TypeSpeedPlanting || type == TypeStrideWarping;
}

/*-------------------------------------------------------------------------*/

static bool
IsFiniteRotation( const MATH::TFloat32Quaternion& rotation )
{
    return rotation.IsFinite() && rotation.GetLength() > 0.5f && rotation.GetLength() < 2.0f;
}

/*-------------------------------------------------------------------------*/

bool
CRetargeterDefinition::Validate( CORE::CString& problem ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<chainMap.size(); ++i )
    {
        if ( chainMap[ i ].source.IsNULLOrEmpty() || chainMap[ i ].target.IsNULLOrEmpty() )
        {
            problem = "chain pair " + CORE::ToString( static_cast< UInt32 >( i ) ) + " lacks a source or target chain name";
            return false;
        }
        for ( size_t other=0; other<i; ++other )
        {
            if ( chainMap[ other ].target == chainMap[ i ].target )
            {
                problem = "the target chain \"" + chainMap[ i ].target + "\" is mapped twice";
                return false;
            }
        }
    }

    for ( size_t i=0; i<ops.size(); ++i )
    {
        const SOp& op = ops[ i ];
        if ( op.type.IsNULLOrEmpty() )
        {
            problem = "operation " + CORE::ToString( static_cast< UInt32 >( i ) ) + " has no type";
            return false;
        }
        if ( !op.name.IsNULLOrEmpty() )
        {
            for ( size_t other=0; other<i; ++other )
            {
                if ( ops[ other ].name == op.name )
                {
                    problem = "the operation name \"" + op.name + "\" is used twice";
                    return false;
                }
            }
        }
        if ( !op.parent.IsNULLOrEmpty() && ( op.parent == op.name || GUCEF_NULL == FindOp( op.parent ) ) )
        {
            problem = "operation \"" + op.name + "\" has the parent \"" + op.parent + "\", which is not another operation";
            return false;
        }
    }

    const SPose* poses[ 2 ] = { &sourcePose, &targetPose };
    for ( int p=0; p<2; ++p )
    {
        if ( !poses[ p ]->rootTranslationOffset.IsFinite() )
        {
            problem = "the root translation offset of a retarget pose is not finite";
            return false;
        }
        GUCEF::map< CORE::CString, MATH::TFloat32Quaternion >::const_iterator i = poses[ p ]->boneRotationOffsets.begin();
        while ( i != poses[ p ]->boneRotationOffsets.end() )
        {
            if ( !IsFiniteRotation( (*i).second ) )
            {
                problem = "the rotation offset of bone \"" + (*i).first + "\" is not a finite rotation";
                return false;
            }
            ++i;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRetargeterDefinition::Serialize( CORE::CDataNode& domRootNode                        ,
                                  const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    CORE::CString problem;
    if ( !Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RetargeterDefinition: Cannot write an invalid retargeter: " << problem );
        return false;
    }
    if ( !domRootNode.SetAttribute( "format", CORE::CString( FormatName ) ) ||
         !domRootNode.SetAttribute( "version", FormatVersion )               ||
         !domRootNode.SetAttribute( "sourceIkRig", sourceIkRig )             ||
         !domRootNode.SetAttribute( "targetIkRig", targetIkRig )             )
        return false;
    if ( !WritePose( domRootNode, "sourcePose", sourcePose, settings ) ||
         !WritePose( domRootNode, "targetPose", targetPose, settings ) )
        return false;

    CORE::CDataNode* mapNode = domRootNode.AddChild( "chainMap", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == mapNode )
        return false;
    for ( size_t i=0; i<chainMap.size(); ++i )
    {
        CORE::CDataNode* pairNode = mapNode->AddChild( "pair", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == pairNode                                      ||
             !pairNode->SetAttribute( "source", chainMap[ i ].source )   ||
             !pairNode->SetAttribute( "target", chainMap[ i ].target )   )
            return false;
    }

    CORE::CDataNode* opsNode = domRootNode.AddChild( "ops", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == opsNode )
        return false;
    for ( size_t i=0; i<ops.size(); ++i )
    {
        const SOp& op = ops[ i ];
        CORE::CDataNode* opNode = opsNode->AddChild( "op", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == opNode                       ||
             !opNode->SetAttribute( "type", op.type )   ||
             !opNode->SetAttribute( "name", op.name )   ||
             !opNode->SetAttribute( "parent", op.parent ) ||
             !opNode->SetAttribute( "enabled", op.enabled ) )
            return false;
        CORE::CDataNode* settingsNode = opNode->AddChild( op.settings );
        if ( GUCEF_NULL == settingsNode )
            return false;
        settingsNode->SetName( "settings" );
        settingsNode->SetNodeType( GUCEF_DATATYPE_OBJECT );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRetargeterDefinition::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                    const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    if ( !CheckDocumentFormat( domRootNode, FormatName, FormatVersion ) )
        return false;

    CRetargeterDefinition parsed;
    parsed.sourceIkRig = ReadStringMember( domRootNode, "sourceIkRig" );
    parsed.targetIkRig = ReadStringMember( domRootNode, "targetIkRig" );
    if ( !ReadPose( domRootNode, "sourcePose", parsed.sourcePose, settings ) ||
         !ReadPose( domRootNode, "targetPose", parsed.targetPose, settings ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RetargeterDefinition: A retarget pose has an invalid offset or rotation" );
        return false;
    }

    const CORE::CDataNode* mapNode = domRootNode.FindChild( "chainMap" );
    if ( GUCEF_NULL != mapNode )
    {
        CORE::CDataNode::const_iterator i = mapNode->ConstBegin();
        while ( i != mapNode->ConstEnd() )
        {
            SChainPair pair;
            pair.source = ReadStringMember( *(*i), "source" );
            pair.target = ReadStringMember( *(*i), "target" );
            parsed.chainMap.push_back( pair );
            ++i;
        }
    }

    const CORE::CDataNode* opsNode = domRootNode.FindChild( "ops" );
    if ( GUCEF_NULL != opsNode )
    {
        CORE::CDataNode::const_iterator i = opsNode->ConstBegin();
        while ( i != opsNode->ConstEnd() )
        {
            SOp op;
            op.type = ReadStringMember( *(*i), "type" );
            op.name = ReadStringMember( *(*i), "name" );
            op.parent = ReadStringMember( *(*i), "parent" );
            op.enabled = (*i)->GetAttributeValueOrChildValueByName( "enabled" ).AsBool( true, true );
            const CORE::CDataNode* settingsNode = (*i)->FindChild( "settings" );
            if ( GUCEF_NULL != settingsNode )
                op.settings = *settingsNode;
            parsed.ops.push_back( op );
            ++i;
        }
    }

    CORE::CString problem;
    if ( !parsed.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RetargeterDefinition: Invalid retargeter: " << problem );
        return false;
    }
    *this = parsed;
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CRetargeterDefinition::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CRetargeterDefinition( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRetargeterDefinition::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::ANIMATION::CRetargeterDefinition";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
