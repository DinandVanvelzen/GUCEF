/*
 *  gucefASSETSTORE_TestApp: Test application for the gucefASSETSTORE module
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

#ifndef TESTASSETPROMPTRECIPE_H
#define TESTASSETPROMPTRECIPE_H

/*
 *  Reading the recipes of the prompts of the asset tools (ASSETSTORE::CAssetToolPrompt) as a model that follows them does,
 *  and checking them against the tool list of the server that serves them. Header only: the test applications of the
 *  asset tools and of the workbench use it.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CJSONSCHEMA_H
#include "gucefCORE_CJsonSchema.h"
#define GUCEF_CORE_CJSONSCHEMA_H
#endif /* GUCEF_CORE_CJSONSCHEMA_H ? */

#ifndef GUCEF_CORE_CJSONSCHEMAVALIDATOR_H
#include "gucefCORE_CJsonSchemaValidator.h"
#define GUCEF_CORE_CJSONSCHEMAVALIDATOR_H
#endif /* GUCEF_CORE_CJSONSCHEMAVALIDATOR_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace ASSETPROMPTTEST {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A call of a recipe */
struct SCall
{
    GUCEF::CORE::CString tool;
    GUCEF::CORE::CString arguments;     /**< a JSON object with placeholders, or "<...>" for all of them */
};
typedef GUCEF::vector< SCall > TCallVector;
typedef GUCEF::map< GUCEF::CORE::CString, GUCEF::CORE::CDataNode > TSchemaMap;      /**< tool name to input schema */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** The recipe and the data message of a prompts/get response; false when it is no prompt result */
inline bool
ReadPrompt( const GUCEF::CORE::CDataNode& response, GUCEF::CORE::CString& recipe, GUCEF::CORE::CString& data )
{
    recipe.Clear();
    data.Clear();
    const GUCEF::CORE::CDataNode* result = response.FindChild( "result" );
    const GUCEF::CORE::CDataNode* messages = GUCEF_NULL == result ? GUCEF_NULL : result->FindChild( "messages" );
    if ( GUCEF_NULL == messages )
        return false;
    GUCEF::UInt32 index = 0;
    for ( GUCEF::CORE::CDataNode::const_iterator i = messages->ConstBegin(); i != messages->ConstEnd(); ++i, ++index )
    {
        const GUCEF::CORE::CDataNode* content = (*i)->FindChild( "content" );
        if ( GUCEF_NULL == content )
            return false;
        const GUCEF::CORE::CString text = content->GetAttributeValueOrChildValueByName( "text" ).AsString( GUCEF::CORE::CString::Empty, true );
        if ( 0 == index )
            recipe = text;
        else
            data += text;
    }
    return !recipe.IsNULLOrEmpty();
}

/** The calls of a recipe, in order: the lines "Call <tool> <arguments>" */
inline void
ParseCalls( const GUCEF::CORE::CString& recipe, TCallVector& calls )
{
    calls.clear();
    const GUCEF::CORE::CString::StringVector lines = recipe.ParseElements( '\n', false );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        const GUCEF::CORE::CString line = lines[ i ].Trim( true ).Trim( false );
        if ( 0 != line.HasSubstr( "Call " ) )
            continue;
        const GUCEF::CORE::CString rest = line.CutChars( 5, true );
        const GUCEF::Int32 space = rest.HasChar( ' ' );
        SCall call;
        call.tool = space < 0 ? rest : rest.SubstrToIndex( (GUCEF::UInt32) space, true );
        call.arguments = space < 0 ? GUCEF::CORE::CString::Empty : rest.CutChars( (GUCEF::UInt32) space + 1, true );
        calls.push_back( call );
    }
}

/** The names of the calls, joined with ' ' */
inline GUCEF::CORE::CString
ToolOrder( const TCallVector& calls )
{
    GUCEF::CORE::CString order;
    for ( size_t i=0; i<calls.size(); ++i )
        order += ( 0 == i ? GUCEF::CORE::CString::Empty : GUCEF::CORE::CString( " " ) ) + calls[ i ].tool;
    return order;
}

/** The tools of a tools/list response with their input schemas */
inline bool
ReadToolList( const GUCEF::CORE::CDataNode& response, TSchemaMap& tools )
{
    tools.clear();
    const GUCEF::CORE::CDataNode* result = response.FindChild( "result" );
    const GUCEF::CORE::CDataNode* list = GUCEF_NULL == result ? GUCEF_NULL : result->FindChild( "tools" );
    if ( GUCEF_NULL == list )
        return false;
    for ( GUCEF::CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
    {
        const GUCEF::CORE::CDataNode* schema = (*i)->FindChild( "inputSchema" );
        if ( GUCEF_NULL != schema )
            tools[ (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString() ] = *schema;
    }
    return !tools.empty();
}

/** The names of the prompts of a prompts/list response */
inline GUCEF::CORE::CString::StringSet
PromptNames( const GUCEF::CORE::CDataNode& response )
{
    GUCEF::CORE::CString::StringSet names;
    const GUCEF::CORE::CDataNode* result = response.FindChild( "result" );
    const GUCEF::CORE::CDataNode* list = GUCEF_NULL == result ? GUCEF_NULL : result->FindChild( "prompts" );
    if ( GUCEF_NULL != list )
        for ( GUCEF::CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
            names.insert( (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString() );
    return names;
}

/** The property names and the enum and const values of a schema */
inline void
CollectWords( const GUCEF::CORE::CDataNode& node, GUCEF::CORE::CString::StringSet& properties, GUCEF::CORE::CString::StringSet& values )
{
    if ( "properties" == node.GetName() )
        for ( GUCEF::CORE::CDataNode::const_iterator p = node.ConstBegin(); p != node.ConstEnd(); ++p )
            properties.insert( (*p)->GetName() );
    if ( "enum" == node.GetName() )
        for ( GUCEF::CORE::CDataNode::const_iterator e = node.ConstBegin(); e != node.ConstEnd(); ++e )
            values.insert( (*e)->GetValue().AsString( GUCEF::CORE::CString::Empty, true ) );
    const GUCEF::CORE::CDataNode::TKeyValuePair* constant = node.GetAttribute( "const" );
    if ( GUCEF_NULL != constant )
        values.insert( (*constant).second.AsString( GUCEF::CORE::CString::Empty, true ) );
    for ( GUCEF::CORE::CDataNode::const_iterator c = node.ConstBegin(); c != node.ConstEnd(); ++c )
        CollectWords( *(*c), properties, values );
}

/** Replaces every placeholder of 'values' (the key as it stands in the text, the value as it goes in) */
inline GUCEF::CORE::CString
Fill( const GUCEF::CORE::CString& arguments, const GUCEF::CORE::CString::StringMap& values )
{
    GUCEF::CORE::CString filled = arguments;
    for ( GUCEF::CORE::CString::StringMap::const_iterator v = values.begin(); v != values.end(); ++v )
        filled = filled.ReplaceSubstr( (*v).first, (*v).second );
    return filled;
}

/** Whether the JSON arguments match the input schema of the tool: required and known members, types and enumerations */
inline bool
MatchesSchema( const TSchemaMap& tools, const GUCEF::CORE::CString& tool, const GUCEF::CORE::CString& arguments, GUCEF::CORE::CString& problem )
{
    TSchemaMap::const_iterator schema = tools.find( tool );
    if ( schema == tools.end() )
    {
        problem = "the tool " + tool + " is not listed";
        return false;
    }
    GUCEF::CORE::CJsonSchema compiled;
    GUCEF::CORE::CString error;
    if ( !compiled.Compile( (*schema).second, error ) )
    {
        problem = "the schema of " + tool + " does not compile: " + error;
        return false;
    }
    // wrapped in an object: the top of a parsed document is hoisted
    GUCEF::CORE::CDataNode wrapper;
    if ( !GUCEF::COM::CJsonRpcEndpoint::ParseJsonText( "{\"value\":" + arguments + "}", wrapper ) || GUCEF_NULL == wrapper.FindChild( "value" ) )
    {
        problem = "the arguments of " + tool + " are no JSON object: " + arguments;
        return false;
    }
    GUCEF::CORE::CJsonSchemaValidator::TErrorVector errors;
    if ( !GUCEF::CORE::CJsonSchemaValidator::Validate( compiled, *wrapper.FindChild( "value" ), errors ) )
    {
        problem = "the arguments of " + tool + " do not match its schema";
        for ( size_t i=0; i<errors.size(); ++i )
            problem += "; " + errors[ i ].instancePath + ": " + errors[ i ].message;
        return false;
    }
    return true;
}

/**
 *  Checks a recipe against the tools a server lists: every call names a listed tool, its arguments (the placeholders of
 *  'samples' filled in) match the input schema of the tool, and every word in the text that has the form of a tool name or
 *  of a member name is one: a listed tool, an input member or value of a listed tool, or one of 'resultMembers' (members of
 *  answers the recipe names). False with the first problem
 */
inline bool
CheckRecipe( const GUCEF::CORE::CString& recipe, const TSchemaMap& tools, const GUCEF::CORE::CString::StringSet& resultMembers,
             const GUCEF::CORE::CString::StringMap& samples, GUCEF::CORE::CString& problem )
{
    TCallVector calls;
    ParseCalls( recipe, calls );
    if ( calls.empty() )
    {
        problem = "the recipe has no call";
        return false;
    }
    for ( size_t i=0; i<calls.size(); ++i )
    {
        if ( tools.end() == tools.find( calls[ i ].tool ) )
        {
            problem = "the recipe calls " + calls[ i ].tool + ", which is not listed";
            return false;
        }
        if ( 0 == calls[ i ].arguments.HasSubstr( "<" ) )
            continue;
        if ( !MatchesSchema( tools, calls[ i ].tool, Fill( calls[ i ].arguments, samples ), problem ) )
            return false;
    }

    GUCEF::CORE::CString::StringSet properties;
    GUCEF::CORE::CString::StringSet values;
    for ( TSchemaMap::const_iterator t = tools.begin(); t != tools.end(); ++t )
        CollectWords( (*t).second, properties, values );

    const char* text = recipe.C_String();
    const GUCEF::UInt32 size = recipe.ByteSize() - 1;
    GUCEF::UInt32 start = 0;
    for ( GUCEF::UInt32 i=0; i<=size; ++i )
    {
        const char c = i < size ? text[ i ] : ' ';
        if ( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '_' == c )
            continue;
        if ( i > start )
        {
            bool underscore = false;
            bool camel = false;
            for ( GUCEF::UInt32 n=start; n<i; ++n )
            {
                underscore = underscore || '_' == text[ n ];
                camel = camel || ( n > start && text[ n ] >= 'A' && text[ n ] <= 'Z' && text[ n-1 ] >= 'a' && text[ n-1 ] <= 'z' && text[ start ] >= 'a' && text[ start ] <= 'z' );
            }
            if ( underscore || camel )
            {
                GUCEF::CORE::CString word;
                word.Set( text + start, i - start );
                const bool known = tools.end() != tools.find( word ) || values.end() != values.find( word ) ||
                                   ( camel && ( properties.end() != properties.find( word ) || resultMembers.end() != resultMembers.find( word ) ) );
                if ( !known )
                {
                    problem = "the recipe names \"" + word + "\", which is no listed tool and no member or value of one";
                    return false;
                }
            }
        }
        start = i + 1;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETPROMPTTEST */

/*-------------------------------------------------------------------------*/

#endif /* TESTASSETPROMPTRECIPE_H ? */
