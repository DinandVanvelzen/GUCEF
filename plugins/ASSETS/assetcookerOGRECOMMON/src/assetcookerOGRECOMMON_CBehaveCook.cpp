/*
 *  assetcookerOGRECOMMON: GUCEF asset converter plugin: the cook step of behavior trees, blackboards and environment queries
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

#ifndef GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#include "gucefBEHAVETREE_CBehaviorTreeDefinition.h"
#define GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBEHAVIORTREEDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#include "gucefBEHAVETREE_CBlackboardDefinition.h"
#define GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CBLACKBOARDDEFINITION_H ? */

#ifndef GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H
#include "gucefBEHAVETREE_CEnvQueryDefinition.h"
#define GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H
#endif /* GUCEF_BEHAVETREE_CENVQUERYDEFINITION_H ? */

#include "assetcookerOGRECOMMON_CBehaveCook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCOOKER {
namespace OGRECOMMON {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CBehaveCook::CBehaveCook( const CORE::CString& kind )
    : CIDataObjectCookStep()
    , m_kind( kind )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CBehaveCook::~CBehaveCook()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString
CBehaveCook::GetKind( void ) const
{GUCEF_TRACE;

    return m_kind;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CBehaveCook::GetFileExtension( void ) const
{GUCEF_TRACE;

    // "gupbt", "gupbb" or "gupeqs"
    if ( ASSETCONVERTER::CAssetDataObject::KindBlackboard == m_kind )
        return BEHAVETREE::CBlackboardDefinition::FormatName;
    if ( ASSETCONVERTER::CAssetDataObject::KindEnvQuery == m_kind )
        return BEHAVETREE::CEnvQueryDefinition::FormatName;
    return BEHAVETREE::CBehaviorTreeDefinition::FormatName;
}

/*-------------------------------------------------------------------------*/

bool
CBehaveCook::Cook( const ASSETCONVERTER::CAssetDataObject& object, const CORE::CString& fileName, const CORE::CString::StringVector& references, CDataObjectCookContext& context )
{GUCEF_TRACE;

    CORE::CString problem;
    CORE::CDataNode document( "document", GUCEF_DATATYPE_OBJECT );

    if ( ASSETCONVERTER::CAssetDataObject::KindBlackboard == m_kind )
    {
        BEHAVETREE::CBlackboardDefinition definition;
        if ( !definition.LoadConfig( object.m_payload ) )
        {
            context.GetReport().AddError( context.GetSourceName(), object.m_name, "the payload is not a blackboard document" );
            return false;
        }
        if ( !definition.Validate( problem ) )
        {
            context.GetReport().AddError( context.GetSourceName(), object.m_name, "the blackboard is not valid: " + problem );
            return false;
        }
        if ( !definition.SaveConfig( document ) )
        {
            context.GetReport().AddError( context.GetSourceName(), object.m_name, "the blackboard cannot be written" );
            return false;
        }
    }
    else
    if ( ASSETCONVERTER::CAssetDataObject::KindEnvQuery == m_kind )
    {
        BEHAVETREE::CEnvQueryDefinition definition;
        if ( !definition.LoadConfig( object.m_payload ) )
        {
            context.GetReport().AddError( context.GetSourceName(), object.m_name, "the payload is not an environment query document" );
            return false;
        }
        if ( !definition.Validate( problem ) )
        {
            context.GetReport().AddError( context.GetSourceName(), object.m_name, "the environment query is not valid: " + problem );
            return false;
        }
        if ( !definition.SaveConfig( document ) )
        {
            context.GetReport().AddError( context.GetSourceName(), object.m_name, "the environment query cannot be written" );
            return false;
        }
    }
    else
    {
        BEHAVETREE::CBehaviorTreeDefinition definition;
        if ( !definition.LoadConfig( object.m_payload ) )
        {
            context.GetReport().AddError( context.GetSourceName(), object.m_name, "the payload is not a behavior tree document" );
            return false;
        }
        if ( !definition.Validate( problem ) )
        {
            context.GetReport().AddError( context.GetSourceName(), object.m_name, "the behavior tree is not valid: " + problem );
            return false;
        }
        if ( !definition.SaveConfig( document ) )
        {
            context.GetReport().AddError( context.GetSourceName(), object.m_name, "the behavior tree cannot be written" );
            return false;
        }
    }
    return context.WriteDocument( fileName, document, references );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OGRECOMMON */
}; /* namespace ASSETCOOKER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
