/*
 *  GUCEF module providing artificial intelligence: blackboards, behavior trees and environment queries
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

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#include "gucefBEHAVETREE_CBehaveConfigSupport.h"
#define GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H
#endif /* GUCEF_BEHAVETREE_CBEHAVECONFIGSUPPORT_H ? */

#ifndef GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#include "gucefBEHAVETREE_CBehaveEnumNames.h"
#define GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H
#endif /* GUCEF_BEHAVETREE_CBEHAVEENUMNAMES_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARD_H
#include "gucefBEHAVETREE_CBlackboard.h"
#define GUCEF_BEHAVETREE_CBLACKBOARD_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARD_H ? */

#ifndef GUCEF_BEHAVETREE_CENVQUERYINSTANCE_H
#include "gucefBEHAVETREE_CEnvQueryInstance.h"
#define GUCEF_BEHAVETREE_CENVQUERYINSTANCE_H
#endif /* GUCEF_BEHAVETREE_CENVQUERYINSTANCE_H ? */

#ifndef GUCEF_BEHAVETREE_CIBEHAVEAGENT_H
#include "gucefBEHAVETREE_CIBehaveAgent.h"
#define GUCEF_BEHAVETREE_CIBEHAVEAGENT_H
#endif /* GUCEF_BEHAVETREE_CIBEHAVEAGENT_H ? */

#include "gucefBEHAVETREE_CBehaveEnvQueryTask.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace BEHAVETREE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const CString CBehaveEnvQueryTask::QueryClass = "gucef.runEnvQuery";

/*-------------------------------------------------------------------------*/

CBehaveEnvQueryTask::CBehaveEnvQueryTask( const CIEnvQueryWorld& world, const UInt64 randomSeed )
    : CIExternalTaskHandler()
    , m_world( &world )
    , m_queries()
    , m_nextSeed( randomSeed )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaveEnvQueryTask::~CBehaveEnvQueryTask()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnvQueryTask::RegisterQuery( const CEnvQueryDefinition& query )
{GUCEF_TRACE;

    CString problem;
    if ( query.GetName().IsNULLOrEmpty() || !query.Validate( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaveEnvQueryTask: the query \"" << query.GetName() << "\" is not valid: " << problem );
        return false;
    }
    m_queries[ query.GetName() ] = query;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnvQueryTask::UnregisterQuery( const CString& name )
{GUCEF_TRACE;

    return 0 != m_queries.erase( name );
}

/*-------------------------------------------------------------------------*/

bool
CBehaveEnvQueryTask::RunQuery( const CORE::CDataNode& parameters, CBlackboard& blackboard, const CIBehaveAgent& agent )
{GUCEF_TRACE;

    const CString keyName = CBehaveConfigSupport::ReadString( parameters, "key" );
    const CString queryName = CBehaveConfigSupport::ReadString( parameters, "query" );
    const TQueryMap::const_iterator found = m_queries.find( queryName );
    if ( found == m_queries.end() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaveEnvQueryTask: the query \"" << queryName << "\" is not registered" );
        return false;
    }

    CEnvQueryDefinition query( (*found).second );
    TEnvQueryRunMode runMode = query.GetRunMode();
    if ( CBehaveEnumNames::FromString( CBehaveConfigSupport::ReadString( parameters, "runMode" ), runMode ) )
        query.SetRunMode( runMode );

    CEnvQueryInstance instance( query, *m_world, m_nextSeed++ );
    MATH::TFloat32Vector3D location( 0.0f, 0.0f, 0.0f );
    if ( agent.GetLocation( location ) )
        instance.SetQuerierLocation( location );
    const CORE::CDataNode* numbers = parameters.FindChild( "queryParameters" );
    if ( GUCEF_NULL != numbers )
        for ( CORE::CDataNode::TAttributeMap::const_iterator i = numbers->AttributeBegin(); i != numbers->AttributeEnd(); ++i )
            instance.SetParameter( (*i).first, (*i).second.AsFloat32() );
    const CORE::CDataNode* keys = parameters.FindChild( "queryParameterKeys" );
    if ( GUCEF_NULL != keys )
        for ( CORE::CDataNode::TAttributeMap::const_iterator i = keys->AttributeBegin(); i != keys->AttributeEnd(); ++i )
        {
            const CBlackboardValue* value = blackboard.GetValue( (*i).second.AsString() );
            if ( GUCEF_NULL != value && value->IsSet() )
                instance.SetParameter( (*i).first, BLACKBOARDKEYTYPE_FLOAT == value->GetKeyType() ? value->GetFloat() : (Float32) value->GetInt() );
        }

    const CEnvQueryItem* best = instance.Run() ? instance.GetBestItem() : GUCEF_NULL;
    if ( GUCEF_NULL == best )
    {
        if ( CBehaveConfigSupport::ReadBool( parameters, "clearOnFailure", false ) )
            blackboard.ClearValue( keyName );
        return false;
    }
    const CBlackboardValue* target = blackboard.GetValue( keyName );
    if ( GUCEF_NULL == target )
        return keyName.IsNULLOrEmpty();
    if ( BLACKBOARDKEYTYPE_VECTOR == target->GetKeyType() )
        return blackboard.SetVector( keyName, best->GetLocation() );
    return BLACKBOARDKEYTYPE_OBJECT == target->GetKeyType() && 0 != best->GetObjectId() && blackboard.SetObject( keyName, best->GetObjectId() );
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaveEnvQueryTask::Start( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId )
{GUCEF_TRACE;

    return RunQuery( parameters, blackboard, agent ) ? BEHAVENODESTATUS_SUCCEEDED : BEHAVENODESTATUS_FAILED;
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaveEnvQueryTask::Tick( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId, const Float32 deltaSeconds )
{GUCEF_TRACE;

    return BEHAVENODESTATUS_FAILED;
}

/*-------------------------------------------------------------------------*/

void
CBehaveEnvQueryTask::Abort( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
