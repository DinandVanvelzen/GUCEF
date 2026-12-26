/*
 *  AssetConverterLib: the key of a build step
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

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#include "AssetConverterLib_CPackBuildStep.h"
#define ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEP_H ? */

#include "AssetConverterLib_CPackBuildStepKey.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef GUCEF::map< CORE::CString, CORE::CString > TTextMap;

/*-------------------------------------------------------------------------*/

/** As the key has it: a number reads the same whether it was calculated or loaded */
CORE::CString
MakeValueText( const CORE::CVariant& value )
{GUCEF_TRACE;

    return value.IsNumber() ? CCanonicalJson::FormatValue( value ) : value.AsString();
}

/*-------------------------------------------------------------------------*/

/** Every value of a document with its path, whether it is held as an attribute or as a child */
void
CollectValues( const CORE::CDataNode& node, const CORE::CString& path, TTextMap& values )
{GUCEF_TRACE;

    CORE::CDataNode::TAttributeMap::const_iterator a = node.AttributeBegin();
    while ( a != node.AttributeEnd() )
    {
        values[ path.IsNULLOrEmpty() ? (*a).first : path + "." + (*a).first ] = MakeValueText( (*a).second );
        ++a;
    }
    UInt32 number = 0;
    CORE::CDataNode::const_iterator c = node.ConstBegin();
    while ( c != node.ConstEnd() )
    {
        const CORE::CDataNode& child = *(*c);
        const CORE::CString name = child.GetName().IsNULLOrEmpty() ? CORE::UInt32ToString( ++number ) : child.GetName();
        const CORE::CString childPath = path.IsNULLOrEmpty() ? name : path + "." + name;
        if ( child.HasChildren() || child.GetAttCount() > 0 )
            CollectValues( child, childPath, values );
        else
            values[ childPath ] = MakeValueText( child.GetValue() );
        ++c;
    }
}

/*-------------------------------------------------------------------------*/

/** "x from 1 to 2" for each value that differs, a few of them */
CORE::CString
DescribeValues( const CORE::CDataNode* previous, const CORE::CDataNode* current )
{GUCEF_TRACE;

    static const UInt32 maxNamed = 3;
    TTextMap before;
    TTextMap after;
    if ( GUCEF_NULL != previous )
        CollectValues( *previous, CORE::CString::Empty, before );
    if ( GUCEF_NULL != current )
        CollectValues( *current, CORE::CString::Empty, after );

    CORE::CString text;
    UInt32 count = 0;
    TTextMap all( before );
    all.insert( after.begin(), after.end() );
    TTextMap::const_iterator i = all.begin();
    while ( i != all.end() )
    {
        const CORE::CString& name = (*i).first;
        TTextMap::const_iterator b = before.find( name );
        TTextMap::const_iterator n = after.find( name );
        ++i;
        if ( b != before.end() && n != after.end() && (*b).second == (*n).second )
            continue;
        ++count;
        if ( count > maxNamed )
            continue;
        if ( !text.IsNULLOrEmpty() )
            text += ", ";
        text += name;
        if ( b == before.end() )
            text += " is new (" + (*n).second + ")";
        else
        if ( n == after.end() )
            text += " is gone";
        else
            text += " from " + (*b).second + " to " + (*n).second;
    }
    if ( count > maxNamed )
        text += " and " + CORE::UInt32ToString( count - maxNamed ) + " more";
    return text;
}

}

/*-------------------------------------------------------------------------*/

bool
CPackBuildStepKey::Make( const CPackBuildStep& step, UInt32 operationVersion, const CORE::CString::StringVector& inputDigests, const CORE::CDataNode& pluginVersions, CORE::CDataNode& parts, CORE::CString& key )
{GUCEF_TRACE;

    key.Clear();
    parts = CORE::CDataNode( "keyParts", GUCEF_DATATYPE_OBJECT );
    parts.SetAttribute( "op", step.GetOperation() );
    parts.SetAttribute( "version", operationVersion );
    CPackProject::WriteTextList( parts, "inputs", inputDigests );
    CPackProject::WriteObject( parts, "settings", step.GetSettings() );
    CPackProject::WriteObject( parts, "plugins", pluginVersions );
    if ( step.GetOperation().IsNULLOrEmpty() || inputDigests.empty() )
        return false;
    for ( size_t i=0; i<inputDigests.size(); ++i )
        if ( inputDigests[ i ].IsNULLOrEmpty() )
            return false;
    key = CCanonicalJson::Hash( parts );
    return !key.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackBuildStepKey::DescribeDifference( const CORE::CDataNode& previousParts, const CORE::CDataNode& parts )
{GUCEF_TRACE;

    const CORE::CString previousOperation = CPackProject::ReadText( previousParts, "op" );
    const CORE::CString operation = CPackProject::ReadText( parts, "op" );
    if ( previousOperation != operation )
        return "the operation changed from " + previousOperation + " to " + operation;

    CORE::CString text;
    const CORE::CString previousVersion = CPackProject::ReadText( previousParts, "version" );
    const CORE::CString version = CPackProject::ReadText( parts, "version" );
    if ( previousVersion != version )
        text = "the operation changed from version " + previousVersion + " to " + version;

    CORE::CString::StringVector previousInputs;
    CORE::CString::StringVector inputs;
    CPackProject::ReadTextList( previousParts, "inputs", previousInputs );
    CPackProject::ReadTextList( parts, "inputs", inputs );
    if ( previousInputs != inputs )
        text += CORE::CString( text.IsNULLOrEmpty() ? "" : "; " ) + "an input changed";

    const CORE::CString settings = DescribeValues( previousParts.FindChild( "settings" ), parts.FindChild( "settings" ) );
    if ( !settings.IsNULLOrEmpty() )
        text += CORE::CString( text.IsNULLOrEmpty() ? "" : "; " ) + "the settings changed: " + settings;
    const CORE::CString plugins = DescribeValues( previousParts.FindChild( "plugins" ), parts.FindChild( "plugins" ) );
    if ( !plugins.IsNULLOrEmpty() )
        text += CORE::CString( text.IsNULLOrEmpty() ? "" : "; " ) + "a tool changed: " + plugins;
    return text;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
