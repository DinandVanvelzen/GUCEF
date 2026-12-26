/*
 *  AssetConverterLib: runs a file with operations on pack projects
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H
#include "AssetConverterLib_CPackProjectOperationRequest.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONREQUEST_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#include "AssetConverterLib_CPackProjectOperations.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#include "AssetConverterLib_CPackProjectOperationResult.h"
#define ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTOPERATIONRESULT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H
#include "AssetConverterLib_CPackProjectSchema.h"
#define ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTSCHEMA_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "AssetConverterLib_CPackProjectScript.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackProjectScript::FormatName = "gucef-pack-script";
const UInt32 CPackProjectScript::FormatVersion;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const char* const PlaceholderStart = "${";
const char* const PlaceholderEnd = "}";

/*-------------------------------------------------------------------------*/

/** The value at "name.member.0.member"; false when there is none or it is an object or a list */
bool
FindValue( const CORE::CDataNode& values, const CORE::CString& path, CORE::CVariant& result )
{GUCEF_TRACE;

    const CORE::CString::StringVector names = path.ParseElements( '.', true );
    const CORE::CDataNode* node = &values;
    for ( size_t n=0; n<names.size(); ++n )
    {
        const bool isLast = n+1 == names.size();
        if ( isLast && node->IsAttribute( names[ n ] ) )
        {
            result = node->GetAttributeValue( names[ n ] );
            return true;
        }
        const CORE::CDataNode* child = GUCEF_NULL;
        if ( GUCEF_DATATYPE_ARRAY == node->GetNodeType() )
        {
            const bool isNumber = !names[ n ].IsNULLOrEmpty() && names[ n ].Length() < 9 && names[ n ].GetNonMatchCharactersCount( "0123456789" ) == 0;
            UInt32 wanted = isNumber ? CORE::StringToUInt32( names[ n ] ) : GUCEF_UINT32MAX;
            for ( CORE::CDataNode::const_iterator c = node->ConstBegin(); c != node->ConstEnd() && GUCEF_NULL == child; ++c )
                if ( 0 == wanted-- )
                    child = *c;
        }
        else
            child = node->FindChild( names[ n ] );
        if ( GUCEF_NULL == child )
            return false;
        if ( isLast )
        {
            if ( GUCEF_DATATYPE_ARRAY == child->GetNodeType() || GUCEF_DATATYPE_OBJECT == child->GetNodeType() || child->HasChildren() || child->GetAttCount() > 0 )
                return false;
            result = child->GetValue();
            return true;
        }
        node = child;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Fills in every text of the tree */
bool
SubstituteTree( CORE::CDataNode& node, const CORE::CDataNode& values, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CDataNode::TAttributeMap attributes( node.AttributeBegin(), node.AttributeEnd() );
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = attributes.begin(); a != attributes.end(); ++a )
    {
        CORE::CVariant value;
        if ( !(*a).second.IsString() )
            continue;
        if ( !CPackProjectScript::Substitute( (*a).second.AsString(), values, value, reason ) )
            return false;
        node.SetAttribute( (*a).first, value );
    }
    if ( node.GetValue().IsString() && !node.GetValue().IsNULLOrEmpty() )
    {
        CORE::CVariant value;
        if ( !CPackProjectScript::Substitute( node.GetValue().AsString(), values, value, reason ) )
            return false;
        node.SetValue( value );
    }
    for ( CORE::CDataNode::iterator c = node.Begin(); c != node.End(); ++c )
        if ( !SubstituteTree( *(*c), values, reason ) )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

/** What counts as no: nothing, false, zero, and the texts for these */
bool
IsSet( const CORE::CVariant& value )
{GUCEF_TRACE;

    const CORE::CString text = value.AsString().Lowercase();
    return !text.IsNULLOrEmpty() && "0" != text && "false" != text && "null" != text;
}

/*-------------------------------------------------------------------------*/

bool
AddFault( TPackProjectProblemVector& problems, const CORE::CString& code, const CORE::CString& text, const CORE::CString& place )
{GUCEF_TRACE;

    CPackProjectProblem problem = CPackProjectProblem::Make( PACKPROBLEMSEVERITY_ERROR, code, text );
    problem.SetPlace( place );
    problems.push_back( problem );
    return false;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackProjectScript::CPackProjectScript( void )
    : m_document()
    , m_parameters()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CPackProjectScript::Load( const CORE::CString& text, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    m_document = CORE::CDataNode();
    CORE::CDataNode loaded;
    if ( !CCanonicalJson::Parse( text, loaded ) )
        return AddFault( problems, CPackProjectProblem::CodeUnreadable, "The script is not JSON", CORE::CString::Empty );
    if ( FormatName != CPackProject::ReadText( loaded, "format" ) )
        return AddFault( problems, CPackProjectProblem::CodeSchema, "This is no pack script: the member \"format\" is not \"" + FormatName + "\"", "/format" );
    if ( FormatVersion != CPackProject::ReadNumber( loaded, "formatVersion", 0 ) )
        return AddFault( problems, CPackProjectProblem::CodeVersion, "The format version of the script is not known to this version, which reads version " + CORE::UInt32ToString( FormatVersion ), "/formatVersion" );
    if ( !CPackProjectSchema::Validate( CPackProjectSchema::GetScriptSchema(), loaded, problems ) )
        return false;

    CORE::CString::StringSet names;
    const CORE::CDataNode* given = loaded.FindChild( "parameters" );
    if ( GUCEF_NULL != given )
        for ( CORE::CDataNode::TAttributeMap::const_iterator a = given->AttributeBegin(); a != given->AttributeEnd(); ++a )
            names.insert( (*a).first );
    bool isValid = true;
    UInt32 number = 0;
    const CORE::CDataNode* steps = loaded.FindChild( "steps" );
    for ( CORE::CDataNode::const_iterator s = steps->ConstBegin(); s != steps->ConstEnd(); ++s, ++number )
    {
        const CORE::CString place = "/steps/" + CORE::UInt32ToString( number );
        const CORE::CString operation = CPackProject::ReadText( *(*s), "op" );
        const CORE::CString id = CPackProject::ReadText( *(*s), "id" );
        if ( !CPackProjectOperations::IsKnown( operation ) )
            isValid = AddFault( problems, CPackProjectProblem::CodeUnknownId, "There is no operation \"" + operation + "\"", place + "/op" );
        if ( !id.IsNULLOrEmpty() && !names.insert( id ).second )
            isValid = AddFault( problems, CPackProjectProblem::CodeDuplicateId, "The name \"" + id + "\" is used twice", place + "/id" );
    }
    if ( isValid )
        m_document = loaded;
    return isValid;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectScript::Run( CPackProjectOperations& operations, const CPackProjectOperationRequest& prototype, CORE::CDataNode& results ) const
{GUCEF_TRACE;

    results = CORE::CDataNode( "results", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* entries = results.AddChild( "steps", GUCEF_DATATYPE_ARRAY );
    const CORE::CDataNode* steps = m_document.FindChild( "steps" );
    CORE::CDataNode values( "values", GUCEF_DATATYPE_OBJECT );
    const CORE::CDataNode* declared = m_document.FindChild( "parameters" );
    if ( GUCEF_NULL != declared )
        for ( CORE::CDataNode::TAttributeMap::const_iterator a = declared->AttributeBegin(); a != declared->AttributeEnd(); ++a )
            values.SetAttribute( (*a).first, (*a).second );
    CORE::CString unknown;
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = m_parameters.AttributeBegin(); a != m_parameters.AttributeEnd(); ++a )
    {
        if ( !values.IsAttribute( (*a).first ) )
            unknown = (*a).first;
        values.SetAttribute( (*a).first, (*a).second );
    }
    if ( GUCEF_NULL == steps || !unknown.IsNULLOrEmpty() )
    {
        CPackProjectOperationResult result;
        result.SetError( CPackProjectOperationResult::CodeArguments, GUCEF_NULL == steps ? CORE::CString( "There is no script" ) : "The script has no parameter \"" + unknown + "\"" );
        result.Serialize( *entries->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT ) );
        return false;
    }

    for ( CORE::CDataNode::const_iterator s = steps->ConstBegin(); s != steps->ConstEnd(); ++s )
    {
        const CORE::CDataNode& step = *(*s);
        const CORE::CString id = CPackProject::ReadText( step, "id" );
        const CORE::CString unless = CPackProject::ReadText( step, "unless" );
        CORE::CDataNode* entry = entries->AddChild( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        CPackProjectOperationRequest request( prototype );
        request.SetOperation( CPackProject::ReadText( step, "op" ) );
        request.SetArguments( CORE::CDataNode( "with", GUCEF_DATATYPE_OBJECT ) );
        CPackProject::ReadObject( step, "with", request.GetArguments() );
        request.GetArguments().SetNodeType( GUCEF_DATATYPE_OBJECT );
        entry->SetAttribute( "op", request.GetOperation() );
        CPackProject::WriteText( *entry, "id", id );

        CPackProjectOperationResult result;
        CORE::CVariant condition;
        CORE::CString reason;
        const bool isKnown = Substitute( unless, values, condition, reason );
        if ( isKnown && IsSet( condition ) )
        {
            // its arguments may name the result of another step that was left out
            entry->SetAttribute( "skipped", true );
            continue;
        }
        if ( !isKnown || !SubstituteTree( request.GetArguments(), values, reason ) )
            result.SetError( CPackProjectOperationResult::CodeArguments, reason );
        else
            operations.Run( request, result );
        result.Serialize( *entry );
        if ( !id.IsNULLOrEmpty() )
        {
            CORE::CDataNode document( id, GUCEF_DATATYPE_OBJECT );
            document.Copy( result.GetDocument() );
            document.SetName( id );
            document.SetAttribute( "success", result.IsSuccess() );
            values.AddChild( document );
        }
        if ( !result.IsSuccess() && !CPackProject::ReadFlag( step, "continueOnFailure", false ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectScript::Substitute( const CORE::CString& text, const CORE::CDataNode& values, CORE::CVariant& result, CORE::CString& reason )
{GUCEF_TRACE;

    CORE::CString rest( text );
    CORE::CString filled;
    bool isFirst = true;
    for ( ;; )
    {
        const Int32 start = rest.HasSubstr( PlaceholderStart, true );
        if ( start < 0 )
            break;
        const CORE::CString before = rest.SubstrToIndex( (UInt32) start, true );
        const CORE::CString after = rest.CutChars( (UInt32) start + 2, true, 0 );
        const Int32 end = after.HasSubstr( PlaceholderEnd, true );
        if ( end < 0 )
        {
            reason = "A placeholder in \"" + text + "\" has no end";
            return false;
        }
        const CORE::CString name = after.SubstrToIndex( (UInt32) end, true );
        rest = after.CutChars( (UInt32) end + 1, true, 0 );
        CORE::CVariant value;
        if ( !FindValue( values, name, value ) )
        {
            reason = "There is no single value \"" + name + "\"";
            return false;
        }
        if ( isFirst && before.IsNULLOrEmpty() && rest.IsNULLOrEmpty() )
        {
            result = value;
            return true;
        }
        filled += before + value.AsString();
        isFirst = false;
    }
    result = CORE::CVariant( filled + rest );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
