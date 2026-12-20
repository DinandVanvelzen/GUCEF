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

#include "gucefBEHAVETREE_CBehaveBuiltInTasks.h"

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

const CString CBehaveBuiltInTasks::SetValueClass = "gucef.setValue";
const CString CBehaveBuiltInTasks::ClearValueClass = "gucef.clearValue";
const CString CBehaveBuiltInTasks::AddToNumberClass = "gucef.addToNumber";
const CString CBehaveBuiltInTasks::CopyValueClass = "gucef.copyValue";
const CString CBehaveBuiltInTasks::LogClass = "gucef.log";
const CString CBehaveBuiltInTasks::FinishClass = "gucef.finish";
const CString CBehaveBuiltInTasks::CompareKeysClass = "gucef.compareKeys";

/*-------------------------------------------------------------------------*/

static bool
ReadNumber( const CBlackboardValue& value, Float64& number )
{GUCEF_TRACE;

    switch ( value.GetKeyType() )
    {
        case BLACKBOARDKEYTYPE_INT:
        case BLACKBOARDKEYTYPE_ENUM: number = value.GetInt(); return true;
        case BLACKBOARDKEYTYPE_FLOAT: number = value.GetFloat(); return true;
        case BLACKBOARDKEYTYPE_BOOL: number = value.GetBool() ? 1.0 : 0.0; return true;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

CBehaveBuiltInTasks::CBehaveBuiltInTasks( void )
    : CIExternalTaskHandler()
    , CIExternalDecoratorHandler()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaveBuiltInTasks::~CBehaveBuiltInTasks()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBehaveBuiltInTasks::IsTaskClass( const CString& className )
{GUCEF_TRACE;

    return SetValueClass == className || ClearValueClass == className || AddToNumberClass == className ||
           CopyValueClass == className || LogClass == className || FinishClass == className;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveBuiltInTasks::IsDecoratorClass( const CString& className )
{GUCEF_TRACE;

    return CompareKeysClass == className;
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaveBuiltInTasks::Start( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId )
{GUCEF_TRACE;

    if ( FinishClass == className )
        return CBehaveConfigSupport::ReadString( parameters, "result", "succeeded" ) == "failed" ? BEHAVENODESTATUS_FAILED : BEHAVENODESTATUS_SUCCEEDED;
    if ( LogClass == className )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "BehaveBuiltInTasks: " << CBehaveConfigSupport::ReadString( parameters, "text" ) );
        return BEHAVENODESTATUS_SUCCEEDED;
    }

    const CString keyName = CBehaveConfigSupport::ReadString( parameters, "key" );
    const CBlackboardValue* current = blackboard.GetValue( keyName );
    if ( GUCEF_NULL == current )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaveBuiltInTasks: the key \"" << keyName << "\" of the task " << className << " does not exist" );
        return BEHAVENODESTATUS_FAILED;
    }

    bool isDone = false;
    if ( SetValueClass == className )
    {
        CBlackboardValue value( current->GetKeyType() );
        const CString text = CBehaveConfigSupport::ReadString( parameters, "value" );
        isDone = value.SetFromText( text ) && blackboard.SetValue( keyName, value );
        if ( !isDone )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "BehaveBuiltInTasks: the key \"" << keyName << "\" does not take the value \"" << text << "\"" );
        }
    }
    else if ( ClearValueClass == className )
    {
        isDone = blackboard.ClearValue( keyName );
    }
    else if ( AddToNumberClass == className )
    {
        const Float32 amount = CBehaveConfigSupport::ReadFloat( parameters, "amount", 1.0f );
        if ( BLACKBOARDKEYTYPE_FLOAT == current->GetKeyType() )
            isDone = blackboard.SetFloat( keyName, ( current->IsSet() ? current->GetFloat() : 0.0f ) + amount );
        else if ( BLACKBOARDKEYTYPE_INT == current->GetKeyType() || BLACKBOARDKEYTYPE_ENUM == current->GetKeyType() )
            isDone = blackboard.SetInt( keyName, ( current->IsSet() ? current->GetInt() : 0 ) + (Int32) amount );
    }
    else if ( CopyValueClass == className )
    {
        const CBlackboardValue* source = blackboard.GetValue( CBehaveConfigSupport::ReadString( parameters, "from" ) );
        if ( GUCEF_NULL != source )
        {
            const CBlackboardValue value( *source );
            isDone = blackboard.SetValue( keyName, value );
        }
    }
    return isDone ? BEHAVENODESTATUS_SUCCEEDED : BEHAVENODESTATUS_FAILED;
}

/*-------------------------------------------------------------------------*/

TBehaveNodeStatus
CBehaveBuiltInTasks::Tick( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId, const Float32 deltaSeconds )
{GUCEF_TRACE;

    return BEHAVENODESTATUS_FAILED;
}

/*-------------------------------------------------------------------------*/

void
CBehaveBuiltInTasks::Abort( const CString& className, const CORE::CDataNode& parameters, CBlackboard& blackboard, CIBehaveAgent& agent, const UInt32 nodeId )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CBehaveBuiltInTasks::Evaluate( const CString& className, const CORE::CDataNode& parameters, const CBlackboard& blackboard, const CIBehaveAgent& agent, const UInt32 nodeId )
{GUCEF_TRACE;

    const CBlackboardValue* first = blackboard.GetValue( CBehaveConfigSupport::ReadString( parameters, "key" ) );
    const CBlackboardValue* second = blackboard.GetValue( CBehaveConfigSupport::ReadString( parameters, "otherKey" ) );
    TBlackboardOperation operation = BLACKBOARDOPERATION_EQUAL;
    if ( GUCEF_NULL == first || GUCEF_NULL == second ||
         !CBehaveEnumNames::FromString( CBehaveConfigSupport::ReadString( parameters, "operation", "equal" ), operation ) )
        return false;

    Float64 a = 0.0;
    Float64 b = 0.0;
    if ( first->IsSet() && second->IsSet() && ReadNumber( *first, a ) && ReadNumber( *second, b ) )
    {
        switch ( operation )
        {
            case BLACKBOARDOPERATION_EQUAL: return a == b;
            case BLACKBOARDOPERATION_NOT_EQUAL: return a != b;
            case BLACKBOARDOPERATION_LESS: return a < b;
            case BLACKBOARDOPERATION_LESS_OR_EQUAL: return a <= b;
            case BLACKBOARDOPERATION_GREATER: return a > b;
            case BLACKBOARDOPERATION_GREATER_OR_EQUAL: return a >= b;
            default: return false;
        }
    }
    if ( BLACKBOARDOPERATION_EQUAL == operation )
        return *first == *second;
    return BLACKBOARDOPERATION_NOT_EQUAL == operation && *first != *second;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace BEHAVETREE */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
