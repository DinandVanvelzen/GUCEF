/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#include <string.h>

#include "dvcppstringutils.h"

#include "assetpluginUSD_CUsdTextReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Metadata keys with the type of their value, one after the other; the keys that the Sdf schema and the common USD schemas register */
static const char* const KnownMetadata[] =
{
    // layers
    "colorConfiguration", "asset", "colorManagementSystem", "token", "customLayerData", "dictionary",
    "defaultPrim", "token", "documentation", "string", "endFrame", "double", "endTimeCode", "double",
    "expressionVariables", "dictionary", "framePrecision", "int", "framesPerSecond", "double",
    "hasOwnedSubLayers", "bool", "metersPerUnit", "double", "owner", "string", "sessionOwner", "string",
    "startFrame", "double", "startTimeCode", "double", "timeCodesPerSecond", "double", "upAxis", "token",
    // prims
    "active", "bool", "assetInfo", "dictionary", "clips", "dictionary", "customData", "dictionary",
    "displayGroupOrder", "string[]", "displayName", "string", "hidden", "bool", "instanceable", "bool",
    "prefix", "string", "sdrMetadata", "dictionary", "suffix", "string", "symmetricPeer", "string",
    "symmetryArguments", "dictionary",
    // properties
    "allowedTokens", "token[]", "arraySizeConstraint", "int64", "colorSpace", "token", "connectability", "token",
    "displayGroup", "string", "elementSize", "int", "interpolation", "token", "limits", "dictionary",
    "noLoadHint", "bool", "renderType", "token", "unauthoredValuesIndex", "int"
};

/*-------------------------------------------------------------------------*/

static const char*
FindKnownMetadataType( const CORE::CString& key )
{GUCEF_TRACE;

    for ( UInt32 i=0; i+1<sizeof( KnownMetadata ) / sizeof( KnownMetadata[ 0 ] ); i+=2 )
        if ( key == KnownMetadata[ i ] )
            return KnownMetadata[ i + 1 ];
    return NULL;
}

/*-------------------------------------------------------------------------*/

static bool
ListOpSectionFromKeyword( const CUsdTextToken& token, CUsdValue::EListOpSection& section )
{GUCEF_TRACE;

    if ( token.IsIdentifier( "add" ) ) { section = CUsdValue::LISTOP_ADDED; return true; }
    if ( token.IsIdentifier( "prepend" ) ) { section = CUsdValue::LISTOP_PREPENDED; return true; }
    if ( token.IsIdentifier( "append" ) ) { section = CUsdValue::LISTOP_APPENDED; return true; }
    if ( token.IsIdentifier( "delete" ) ) { section = CUsdValue::LISTOP_DELETED; return true; }
    if ( token.IsIdentifier( "reorder" ) ) { section = CUsdValue::LISTOP_ORDERED; return true; }
    return false;
}

/*-------------------------------------------------------------------------*/

static CUsdValue
MakeStringValue( CUsdValue::EKind kind, const CORE::CString& text )
{GUCEF_TRACE;

    CUsdValue value;
    value.SetString( kind, text );
    return value;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUsdTextReader::CUsdTextReader( void )
    : m_layer( NULL )
    , m_stream( NULL )
    , m_values( NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUsdTextReader::~CUsdTextReader()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::IsText( const UInt8* bytes, UInt64 size )
{GUCEF_TRACE;

    return NULL != bytes && size >= 6 && 0 == memcmp( bytes, "#usda ", 6 );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::Read( const CORE::CDynamicBuffer& bytes, CUsdLayer& out, CORE::CString& error )
{GUCEF_TRACE;

    return Read( static_cast< const char* >( bytes.GetConstBufferPtr() ), bytes.GetDataSize(), out, error );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::Read( const char* text, UInt64 size, CUsdLayer& out, CORE::CString& error )
{GUCEF_TRACE;

    out.Clear();
    error.Clear();
    if ( !IsText( reinterpret_cast< const UInt8* >( text ), size ) )
    {
        error = "The file does not start with the header #usda";
        return false;
    }
    if ( size > 0xFFFFFFF0ULL )
    {
        error = "The text file is larger than 4 GiB";
        return false;
    }
    CUsdTextTokenizer tokenizer( text, size );
    const CORE::CString header = tokenizer.ReadLine();
    CORE::CString version( header.C_String() + 6, header.ByteSize() > 7 ? header.ByteSize() - 7 : 0 );
    // the version is the first word after the identifier
    const CORE::CString::StringVector words = version.ParseElements( ' ', false );
    version = words.empty() ? CORE::CString() : words[ 0 ];

    CUsdTextTokenStream stream( tokenizer );
    CUsdTextValueParser values( stream );
    m_layer = &out;
    m_stream = &stream;
    m_values = &values;
    const bool ok = ParseLayer();
    m_layer = NULL;
    m_stream = NULL;
    m_values = NULL;
    if ( !ok )
    {
        error = stream.HasFailed() ? stream.GetError() : CORE::CString( "The text file cannot be read" );
        out.Clear();
        return false;
    }
    out.SetIsCrate( false );
    out.SetTextVersion( version );
    if ( "1.0" != version )
        out.AddWarning( "The text file has the version '" + version + "', this reader reads the grammar of version 1.0" );
    return true;
}

/*-------------------------------------------------------------------------*/

CUsdValue
CUsdTextReader::MakeBool( bool value )
{GUCEF_TRACE;

    CUsdValue result;
    result.SetNumeric( CUsdValue::SCALAR_BOOL, CUsdValue::SHAPE_SCALAR, 1, false );
    result.AppendInt( value ? 1 : 0 );
    return result;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::IsValidIdentifier( const CORE::CString& name )
{GUCEF_TRACE;

    const char* data = name.C_String();
    const UInt32 length = name.ByteSize() > 0 ? name.ByteSize() - 1 : 0;
    if ( 0 == length )
        return false;
    for ( UInt32 i=0; i<length; ++i )
    {
        const char c = data[ i ];
        const bool isLetter = ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || '_' == c || ( (unsigned char) c ) >= 0x80;
        const bool isDigit = c >= '0' && c <= '9';
        if ( !isLetter && ( 0 == i || !isDigit ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUsdTextReader::SetField( const CUsdPath& path, const char* name, const CUsdValue& value )
{GUCEF_TRACE;

    m_layer->GetOrAddSpec( path, CUsdSpec::SPECTYPE_UNKNOWN ).SetField( name, value );
}

/*-------------------------------------------------------------------------*/

void
CUsdTextReader::SetTokenList( const CUsdPath& path, const char* name, const CORE::CString::StringVector& tokens )
{GUCEF_TRACE;

    CUsdValue list;
    list.SetList( CUsdValue::KIND_TOKEN );
    for ( size_t i=0; i<tokens.size(); ++i )
        list.AddListItem( MakeStringValue( CUsdValue::KIND_TOKEN, tokens[ i ] ) );
    SetField( path, name, list );
}

/*-------------------------------------------------------------------------*/

void
CUsdTextReader::ApplyListOp( const CUsdPath& path, const char* field, CUsdValue::EKind itemKind, CUsdValue::EListOpSection section, const GUCEF::vector< CUsdValue >& items )
{GUCEF_TRACE;

    bool isExplicit = false;
    GUCEF::vector< CUsdValue > sections[ CUsdValue::LISTOP_SECTION_COUNT ];
    const CUsdValue* existing = m_layer->GetOrAddSpec( path, CUsdSpec::SPECTYPE_UNKNOWN ).FindField( field );
    if ( NULL != existing && CUsdValue::KIND_LIST_OP == existing->GetKind() )
    {
        isExplicit = existing->IsListOpExplicit();
        for ( UInt32 s=0; s<CUsdValue::LISTOP_SECTION_COUNT; ++s )
            for ( UInt32 i=0; i<existing->GetListOpItemCount( (CUsdValue::EListOpSection) s ); ++i )
                sections[ s ].push_back( existing->GetListOpItem( (CUsdValue::EListOpSection) s, i ) );
    }
    if ( CUsdValue::LISTOP_EXPLICIT == section )
    {
        // setting the explicit list replaces every edit
        isExplicit = true;
        for ( UInt32 s=0; s<CUsdValue::LISTOP_SECTION_COUNT; ++s )
            sections[ s ].clear();
    }
    else
    if ( isExplicit )
    {
        // list editing replaces an explicit list
        isExplicit = false;
        sections[ CUsdValue::LISTOP_EXPLICIT ].clear();
    }
    sections[ section ] = items;

    CUsdValue op;
    op.SetListOp( itemKind, isExplicit );
    for ( UInt32 s=0; s<CUsdValue::LISTOP_SECTION_COUNT; ++s )
        for ( size_t i=0; i<sections[ s ].size(); ++i )
            op.AddListOpItem( (CUsdValue::EListOpSection) s, sections[ s ][ i ] );
    SetField( path, field, op );
}

/*-------------------------------------------------------------------------*/

void
CUsdTextReader::ApplyStringListOp( const CUsdPath& path, const char* field, CUsdValue::EKind itemKind, CUsdValue::EListOpSection section, const CORE::CString::StringVector& strings )
{GUCEF_TRACE;

    GUCEF::vector< CUsdValue > items;
    for ( size_t i=0; i<strings.size(); ++i )
        items.push_back( MakeStringValue( itemKind, strings[ i ] ) );
    ApplyListOp( path, field, itemKind, section, items );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseLayer( void )
{GUCEF_TRACE;

    const CUsdPath root = CUsdPath::AbsoluteRoot();
    m_layer->GetOrAddSpec( root, CUsdSpec::SPECTYPE_PSEUDO_ROOT );
    if ( m_stream->Peek().IsPunctuation( '(' ) && !ParseMetadata( OWNER_LAYER, root ) )
        return false;
    CORE::CString::StringVector rootChildren;
    for ( ;; )
    {
        const CUsdTextToken& token = m_stream->Peek();
        if ( m_stream->HasFailed() )
            return false;
        if ( token.IsEnd() )
            break;
        if ( token.IsIdentifier( "reorder" ) )
        {
            m_stream->Take();
            CORE::CString::StringVector names;
            if ( !m_stream->ExpectIdentifier( "rootPrims" ) || !m_stream->ExpectPunctuation( '=' ) || !m_values->ParseNameList( names ) )
                return false;
            SetTokenList( root, "primOrder", names );
        }
        else
        if ( token.IsIdentifier( "def" ) || token.IsIdentifier( "over" ) || token.IsIdentifier( "class" ) )
        {
            if ( !ParsePrim( root, rootChildren ) )
                return false;
        }
        else
            return m_stream->Fail( "Expected def, over or class but found " + token.Describe() );
    }
    SetTokenList( root, "primChildren", rootChildren );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParsePrim( const CUsdPath& parent, CORE::CString::StringVector& siblings )
{GUCEF_TRACE;

    if ( !m_stream->EnterNesting() )
        return false;
    CORE::CString keyword;
    CORE::CString typeName;
    CORE::CString name;
    if ( !m_stream->TakeIdentifier( keyword ) )
        return false;
    const Int32 specifier = "def" == keyword ? 0 : ( "over" == keyword ? 1 : 2 );
    if ( CUsdTextToken::TYPE_IDENTIFIER == m_stream->Peek().GetType() )
    {
        m_stream->TakeIdentifier( typeName );
        while ( m_stream->AcceptPunctuation( '.' ) )
        {
            CORE::CString part;
            if ( !m_stream->TakeIdentifier( part ) )
                return false;
            typeName += "." + part;
        }
    }
    if ( !m_stream->TakeString( name ) )
        return false;
    if ( !IsValidIdentifier( name ) )
        return m_stream->Fail( "'" + name + "' is not a valid prim name" );

    const CUsdPath path = parent.AppendChild( name );
    if ( m_layer->HasSpec( path ) )
        return m_stream->Fail( "Duplicate prim '" + name + "'" );
    m_layer->GetOrAddSpec( path, CUsdSpec::SPECTYPE_PRIM );
    CUsdValue specifierValue;
    specifierValue.SetEnumeration( CUsdValue::KIND_SPECIFIER, specifier );
    SetField( path, "specifier", specifierValue );
    if ( !typeName.IsNULLOrEmpty() )
        SetField( path, "typeName", MakeStringValue( CUsdValue::KIND_TOKEN, typeName ) );
    siblings.push_back( name );

    if ( m_stream->Peek().IsPunctuation( '(' ) && !ParseMetadata( OWNER_PRIM, path ) )
        return false;
    CORE::CString::StringVector children;
    CORE::CString::StringVector properties;
    if ( !m_stream->ExpectPunctuation( '{' ) || !ParseBody( path, children, properties ) || !m_stream->ExpectPunctuation( '}' ) )
        return false;
    if ( !children.empty() )
        SetTokenList( path, "primChildren", children );
    if ( !properties.empty() )
        SetTokenList( path, "properties", properties );
    m_stream->LeaveNesting();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseBody( const CUsdPath& path, CORE::CString::StringVector& children, CORE::CString::StringVector& properties )
{GUCEF_TRACE;

    for ( ;; )
    {
        if ( m_stream->AcceptPunctuation( ';' ) )
            continue;
        const CUsdTextToken& token = m_stream->Peek();
        if ( m_stream->HasFailed() )
            return false;
        if ( token.IsPunctuation( '}' ) )
            return true;
        if ( token.IsEnd() )
            return m_stream->Fail( "The end of the file is reached inside a prim: a '}' is missing" );
        if ( token.IsIdentifier( "def" ) || token.IsIdentifier( "over" ) || token.IsIdentifier( "class" ) )
        {
            if ( !ParsePrim( path, children ) )
                return false;
        }
        else
        if ( token.IsIdentifier( "variantSet" ) )
        {
            if ( !ParseVariantSet( path ) )
                return false;
        }
        else
        if ( token.IsIdentifier( "reorder" ) )
        {
            if ( !ParseReorder( path ) )
                return false;
        }
        else
        if ( CUsdTextToken::TYPE_IDENTIFIER == token.GetType() )
        {
            if ( !ParseProperty( path, properties ) )
                return false;
        }
        else
            return m_stream->Fail( "Expected a prim or a property but found " + token.Describe() );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseReorder( const CUsdPath& path )
{GUCEF_TRACE;

    m_stream->Take();
    CORE::CString what;
    if ( !m_stream->TakeIdentifier( what ) )
        return false;
    if ( "nameChildren" != what && "properties" != what )
        return m_stream->Fail( "Expected nameChildren or properties after reorder but found '" + what + "'" );
    CORE::CString::StringVector names;
    if ( !m_stream->ExpectPunctuation( '=' ) || !m_values->ParseNameList( names ) )
        return false;
    SetTokenList( path, "nameChildren" == what ? "primOrder" : "propertyOrder", names );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseVariantSet( const CUsdPath& path )
{GUCEF_TRACE;

    m_stream->Take();
    CORE::CString setName;
    if ( !m_stream->TakeString( setName ) || !m_stream->ExpectPunctuation( '=' ) || !m_stream->ExpectPunctuation( '{' ) || !m_stream->EnterNesting() )
        return false;
    if ( setName.IsNULLOrEmpty() )
        return m_stream->Fail( "A variant set has no name" );
    const CUsdPath setPath = path.AppendElementToken( "{" + setName + "=}" );
    if ( !m_layer->HasSpec( setPath ) )
    {
        m_layer->GetOrAddSpec( setPath, CUsdSpec::SPECTYPE_VARIANT_SET );
        // the name joins the variant sets of the prim
        CORE::CString::StringVector setNames;
        CUsdValue existing;
        if ( m_layer->GetField( path, "variantSetChildren", existing ) )
            for ( UInt32 i=0; i<existing.GetListItemCount(); ++i )
                setNames.push_back( existing.GetListItem( i ).GetString() );
        setNames.push_back( setName );
        SetTokenList( path, "variantSetChildren", setNames );
    }
    CORE::CString::StringVector variantNames;
    while ( !m_stream->Peek().IsPunctuation( '}' ) )
    {
        CORE::CString variantName;
        if ( !m_stream->TakeString( variantName ) )
            return false;
        if ( variantName.IsNULLOrEmpty() )
            return m_stream->Fail( "A variant has no name" );
        const CUsdPath variantPath = path.AppendElementToken( "{" + setName + "=" + variantName + "}" );
        m_layer->GetOrAddSpec( variantPath, CUsdSpec::SPECTYPE_VARIANT );
        variantNames.push_back( variantName );
        if ( m_stream->Peek().IsPunctuation( '(' ) && !ParseMetadata( OWNER_PRIM, variantPath ) )
            return false;
        CORE::CString::StringVector children;
        CORE::CString::StringVector properties;
        if ( !m_stream->ExpectPunctuation( '{' ) || !ParseBody( variantPath, children, properties ) || !m_stream->ExpectPunctuation( '}' ) )
            return false;
        if ( !children.empty() )
            SetTokenList( variantPath, "primChildren", children );
        if ( !properties.empty() )
            SetTokenList( variantPath, "properties", properties );
    }
    m_stream->LeaveNesting();
    if ( !m_stream->ExpectPunctuation( '}' ) )
        return false;
    SetTokenList( setPath, "variantChildren", variantNames );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseProperty( const CUsdPath& primPath, CORE::CString::StringVector& properties )
{GUCEF_TRACE;

    CUsdValue::EListOpSection section = CUsdValue::LISTOP_EXPLICIT;
    bool hasKeyword = false;
    if ( ListOpSectionFromKeyword( m_stream->Peek(), section ) && CUsdValue::LISTOP_ORDERED != section && CUsdTextToken::TYPE_IDENTIFIER == m_stream->Peek( 1 ).GetType() )
    {
        hasKeyword = true;
        m_stream->Take();
    }
    else
        section = CUsdValue::LISTOP_EXPLICIT;
    bool custom = false;
    Int32 variability = 0;
    if ( m_stream->Peek().IsIdentifier( "custom" ) )
    {
        custom = true;
        m_stream->Take();
    }
    if ( m_stream->Peek().IsIdentifier( "uniform" ) || m_stream->Peek().IsIdentifier( "config" ) )
    {
        variability = 1;
        m_stream->Take();
    }
    else
    if ( m_stream->Peek().IsIdentifier( "varying" ) )
        m_stream->Take();
    if ( m_stream->Peek().IsIdentifier( "rel" ) )
        return ParseRelationship( primPath, properties, custom, variability, section );
    return ParseAttribute( primPath, properties, custom, variability, section, hasKeyword );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseAttribute( const CUsdPath& primPath, CORE::CString::StringVector& properties, bool custom, Int32 variability, CUsdValue::EListOpSection section, bool hasKeyword )
{GUCEF_TRACE;

    CORE::CString typeName;
    CORE::CString name;
    if ( !m_stream->TakeIdentifier( typeName ) )
        return false;
    bool isArray = false;
    if ( m_stream->AcceptPunctuation( '[' ) )
    {
        if ( !m_stream->ExpectPunctuation( ']' ) )
            return false;
        isArray = true;
    }
    if ( !m_stream->TakeIdentifier( name ) )
        return false;
    const CORE::CString fullTypeName = isArray ? typeName + "[]" : typeName;
    CUsdTextTypeName type;
    if ( !CUsdTextTypeName::Parse( fullTypeName, type ) )
        return m_stream->Fail( "'" + fullTypeName + "' is not the name of a value type" );

    const CUsdPath path = primPath.AppendProperty( name );
    if ( !m_layer->HasSpec( path ) )
    {
        properties.push_back( name );
        m_layer->GetOrAddSpec( path, CUsdSpec::SPECTYPE_ATTRIBUTE );
        SetField( path, "custom", MakeBool( false ) );
    }
    if ( custom )
        SetField( path, "custom", MakeBool( true ) );
    CUsdValue existing;
    if ( m_layer->GetField( path, "typeName", existing ) )
    {
        if ( existing.GetString() != fullTypeName )
            return m_stream->Fail( "The attribute '" + name + "' has the type '" + existing.GetString() + "', it cannot change to '" + fullTypeName + "'" );
    }
    else
        SetField( path, "typeName", MakeStringValue( CUsdValue::KIND_TOKEN, fullTypeName ) );
    if ( m_layer->GetField( path, "variability", existing ) )
    {
        if ( existing.GetEnumeration() != variability )
            return m_stream->Fail( "The attribute '" + name + "' cannot change its variability" );
    }
    else
    {
        CUsdValue variabilityValue;
        variabilityValue.SetEnumeration( CUsdValue::KIND_VARIABILITY, variability );
        SetField( path, "variability", variabilityValue );
    }

    if ( m_stream->AcceptPunctuation( '.' ) )
    {
        CORE::CString what;
        if ( !m_stream->TakeIdentifier( what ) || !m_stream->ExpectPunctuation( '=' ) )
            return false;
        if ( "connect" == what )
            return ParseConnections( path, section );
        if ( hasKeyword )
            return m_stream->Fail( "A list editing keyword is only valid for connections and relationships" );
        if ( "timeSamples" == what )
        {
            CUsdValue samples;
            if ( !m_values->ParseTimeSamples( type, samples ) )
                return false;
            SetField( path, "timeSamples", samples );
            return true;
        }
        if ( "spline" == what )
        {
            if ( !m_values->SkipBraces() )
                return false;
            m_layer->AddWarning( "The spline of " + path.GetText() + " is not read: splines in the text format are not supported" );
            return true;
        }
        return m_stream->Fail( "Expected timeSamples, connect or spline after the '.' but found '" + what + "'" );
    }
    if ( hasKeyword )
        return m_stream->Fail( "A list editing keyword is only valid for connections and relationships" );
    if ( m_stream->AcceptPunctuation( '=' ) )
    {
        CUsdValue value;
        if ( m_stream->Peek().IsIdentifier( "None" ) )
        {
            m_stream->Take();
            value.SetBlock();
        }
        else
        if ( m_stream->Peek().IsIdentifier( "AnimationBlock" ) )
        {
            m_stream->Take();
            value.SetAnimationBlock();
        }
        else
        if ( m_stream->Peek().IsIdentifier( "edit" ) )
            return m_stream->Fail( "An array edit is not supported" );
        else
        if ( !m_values->ParseTypedValue( type, value ) )
            return false;
        SetField( path, "default", value );
    }
    if ( m_stream->Peek().IsPunctuation( '(' ) )
        return ParseMetadata( OWNER_ATTRIBUTE, path );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUsdTextReader::AddTargetSpecs( const CUsdPath& owner, CUsdSpec::ESpecType specType, const char* childrenField, const CORE::CString::StringVector& targets, bool append )
{GUCEF_TRACE;

    CUsdValue children;
    children.SetList( CUsdValue::KIND_PATH );
    CUsdValue existing;
    if ( append && m_layer->GetField( owner, childrenField, existing ) )
        children = existing;
    bool changed = false;
    for ( size_t i=0; i<targets.size(); ++i )
    {
        const CUsdPath targetPath = owner.AppendElementToken( "[" + targets[ i ] + "]" );
        if ( m_layer->HasSpec( targetPath ) )
            continue;
        m_layer->GetOrAddSpec( targetPath, specType );
        children.AddListItem( MakeStringValue( CUsdValue::KIND_PATH, targets[ i ] ) );
        changed = true;
    }
    if ( changed )
        SetField( owner, childrenField, children );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseConnections( const CUsdPath& attributePath, CUsdValue::EListOpSection section )
{GUCEF_TRACE;

    CORE::CString::StringVector paths;
    if ( !m_values->ParsePathList( attributePath.GetParentPath(), paths ) )
        return false;
    if ( CUsdValue::LISTOP_EXPLICIT == section || CUsdValue::LISTOP_ADDED == section )
        AddTargetSpecs( attributePath, CUsdSpec::SPECTYPE_CONNECTION, "connectionChildren", paths, false );
    ApplyStringListOp( attributePath, "connectionPaths", CUsdValue::KIND_PATH, section, paths );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseRelationship( const CUsdPath& primPath, CORE::CString::StringVector& properties, bool custom, Int32 variability, CUsdValue::EListOpSection section )
{GUCEF_TRACE;

    m_stream->Take();
    CORE::CString name;
    if ( !m_stream->TakeIdentifier( name ) )
        return false;
    const CUsdPath path = primPath.AppendProperty( name );
    if ( !m_layer->HasSpec( path ) )
    {
        properties.push_back( name );
        m_layer->GetOrAddSpec( path, CUsdSpec::SPECTYPE_RELATIONSHIP );
    }
    CUsdValue variabilityValue;
    variabilityValue.SetEnumeration( CUsdValue::KIND_VARIABILITY, variability );
    SetField( path, "variability", variabilityValue );
    if ( custom )
        SetField( path, "custom", MakeBool( true ) );

    if ( m_stream->AcceptPunctuation( '.' ) )
    {
        if ( !m_stream->ExpectIdentifier( "default" ) || !m_stream->ExpectPunctuation( '=' ) )
            return false;
        const CUsdTextToken& token = m_stream->Peek();
        if ( CUsdTextToken::TYPE_PATH != token.GetType() )
            return m_stream->Fail( "Expected a scene path but found " + token.Describe() );
        const CORE::CString target = CUsdTextValueParser::MakeAbsolutePath( primPath, token.GetText() );
        m_stream->Take();
        SetField( path, "default", MakeStringValue( CUsdValue::KIND_PATH, target ) );
        return true;
    }
    if ( m_stream->AcceptPunctuation( '[' ) )
    {
        // the declaration of a target on its own
        const CUsdTextToken& token = m_stream->Peek();
        if ( CUsdTextToken::TYPE_PATH != token.GetType() )
            return m_stream->Fail( "Expected a scene path but found " + token.Describe() );
        CORE::CString::StringVector targets;
        targets.push_back( CUsdTextValueParser::MakeAbsolutePath( primPath, token.GetText() ) );
        m_stream->Take();
        AddTargetSpecs( path, CUsdSpec::SPECTYPE_RELATIONSHIP_TARGET, "targetChildren", targets, true );
        return m_stream->ExpectPunctuation( ']' );
    }
    if ( m_stream->AcceptPunctuation( '=' ) )
    {
        CORE::CString::StringVector targets;
        if ( !m_values->ParsePathList( primPath, targets ) )
            return false;
        if ( CUsdValue::LISTOP_EXPLICIT == section || CUsdValue::LISTOP_ADDED == section )
            AddTargetSpecs( path, CUsdSpec::SPECTYPE_RELATIONSHIP_TARGET, "targetChildren", targets, true );
        ApplyStringListOp( path, "targetPaths", CUsdValue::KIND_PATH, section, targets );
    }
    if ( m_stream->Peek().IsPunctuation( '(' ) )
        return ParseMetadata( OWNER_RELATIONSHIP, path );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseMetadata( EOwner owner, const CUsdPath& path )
{GUCEF_TRACE;

    if ( !m_stream->ExpectPunctuation( '(' ) )
        return false;
    for ( ;; )
    {
        if ( m_stream->AcceptPunctuation( ')' ) )
            return true;
        if ( m_stream->AcceptPunctuation( ';' ) )
            continue;
        const CUsdTextToken& token = m_stream->Peek();
        if ( m_stream->HasFailed() )
            return false;
        if ( CUsdTextToken::TYPE_STRING == token.GetType() )
        {
            // a string on its own is the comment
            SetField( path, "comment", MakeStringValue( CUsdValue::KIND_STRING, token.GetText() ) );
            m_stream->Take();
            continue;
        }
        if ( CUsdTextToken::TYPE_IDENTIFIER != token.GetType() )
            return m_stream->Fail( "Expected a metadata field but found " + token.Describe() );
        CUsdValue::EListOpSection section = CUsdValue::LISTOP_EXPLICIT;
        bool hasKeyword = false;
        if ( ListOpSectionFromKeyword( token, section ) && CUsdTextToken::TYPE_IDENTIFIER == m_stream->Peek( 1 ).GetType() )
        {
            hasKeyword = true;
            m_stream->Take();
        }
        else
            section = CUsdValue::LISTOP_EXPLICIT;
        CORE::CString key;
        if ( !m_stream->TakeIdentifier( key ) )
            return false;
        if ( !ParseMetadataValue( owner, path, key, section, hasKeyword ) )
            return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseMetadataValue( EOwner owner, const CUsdPath& path, const CORE::CString& key, CUsdValue::EListOpSection section, bool hasKeyword )
{GUCEF_TRACE;

    if ( !m_stream->ExpectPunctuation( '=' ) )
        return false;
    if ( "doc" == key && !hasKeyword )
    {
        CORE::CString text;
        if ( !m_stream->TakeString( text ) )
            return false;
        SetField( path, "documentation", MakeStringValue( CUsdValue::KIND_STRING, text ) );
        return true;
    }
    if ( "references" == key || "payload" == key )
    {
        const bool isPayload = "payload" == key;
        GUCEF::vector< CUsdValue > items;
        if ( !m_values->ParseReferenceList( isPayload, items ) )
            return false;
        ApplyListOp( path, key.C_String(), isPayload ? CUsdValue::KIND_PAYLOAD : CUsdValue::KIND_REFERENCE, section, items );
        return true;
    }
    if ( "inherits" == key || "specializes" == key )
    {
        CORE::CString::StringVector paths;
        if ( !m_values->ParsePathList( path, paths ) )
            return false;
        ApplyStringListOp( path, "inherits" == key ? "inheritPaths" : "specializes", CUsdValue::KIND_PATH, section, paths );
        return true;
    }
    if ( "variants" == key && !hasKeyword )
        return ParseVariantSelections( path );
    if ( "variantSets" == key )
        return ParseVariantSets( path, section );
    if ( "kind" == key && !hasKeyword )
    {
        CORE::CString text;
        if ( !m_stream->TakeString( text ) )
            return false;
        SetField( path, "kind", MakeStringValue( CUsdValue::KIND_TOKEN, text ) );
        return true;
    }
    if ( "permission" == key && !hasKeyword )
    {
        CORE::CString text;
        if ( !m_stream->TakeIdentifier( text ) )
            return false;
        if ( "public" != text && "private" != text )
            return m_stream->Fail( "Expected public or private but found '" + text + "'" );
        CUsdValue permission;
        permission.SetEnumeration( CUsdValue::KIND_PERMISSION, "public" == text ? 0 : 1 );
        SetField( path, "permission", permission );
        return true;
    }
    if ( ( "symmetryFunction" == key || "displayUnit" == key ) && !hasKeyword )
    {
        CORE::CString text;
        if ( CUsdTextToken::TYPE_IDENTIFIER == m_stream->Peek().GetType() )
            m_stream->TakeIdentifier( text );
        SetField( path, key.C_String(), MakeStringValue( CUsdValue::KIND_TOKEN, text ) );
        return true;
    }
    if ( ( "prefixSubstitutions" == key || "suffixSubstitutions" == key ) && !hasKeyword )
        return ParseSubstitutions( path, key );
    if ( "relocates" == key && !hasKeyword )
        return ParseRelocates( owner, path );
    if ( "subLayers" == key && OWNER_LAYER == owner && !hasKeyword )
        return ParseSubLayers( path );
    return ParseGenericMetadata( path, key, section, hasKeyword );
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseGenericMetadata( const CUsdPath& path, const CORE::CString& key, CUsdValue::EListOpSection section, bool hasKeyword )
{GUCEF_TRACE;

    const bool isListOp = hasKeyword || "apiSchemas" == key || "clipSets" == key;
    if ( isListOp )
    {
        // the items are tokens for the API schemas, strings for any other list
        CORE::CString::StringVector names;
        if ( m_stream->Peek().IsIdentifier( "None" ) )
            m_stream->Take();
        else
        if ( !m_values->ParseNameList( names ) )
            return false;
        ApplyStringListOp( path, key.C_String(), "apiSchemas" == key ? CUsdValue::KIND_TOKEN : CUsdValue::KIND_STRING, section, names );
        return true;
    }
    CUsdValue value;
    const char* typeName = FindKnownMetadataType( key );
    if ( m_stream->Peek().IsIdentifier( "None" ) )
    {
        m_stream->Take();
        value.SetBlock();
    }
    else
    if ( NULL != typeName )
    {
        CUsdTextTypeName type;
        if ( !CUsdTextTypeName::Parse( typeName, type ) || !m_values->ParseTypedValue( type, value ) )
            return false;
    }
    else
    if ( !m_values->ParseInferredValue( value ) )
        return false;
    SetField( path, key.C_String(), value );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseVariantSelections( const CUsdPath& path )
{GUCEF_TRACE;

    CUsdValue dictionary;
    if ( !m_values->ParseDictionary( dictionary ) )
        return false;
    // several variants statements merge into one selection map
    GUCEF::map< CORE::CString, CORE::CString > selections;
    CUsdValue existing;
    if ( m_layer->GetField( path, "variantSelection", existing ) )
        for ( UInt32 i=0; i<existing.GetEntryCount(); ++i )
            selections[ existing.GetEntryKey( i ) ] = existing.GetEntryValue( i ).GetString();
    for ( UInt32 i=0; i<dictionary.GetEntryCount(); ++i )
    {
        if ( CUsdValue::KIND_STRING != dictionary.GetEntryValue( i ).GetKind() || dictionary.GetEntryValue( i ).IsArray() )
            return m_stream->Fail( "The name of a variant selection has to be a string" );
        selections[ dictionary.GetEntryKey( i ) ] = dictionary.GetEntryValue( i ).GetString();
    }
    CUsdValue result;
    result.SetVariantSelections();
    for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator i=selections.begin(); i!=selections.end(); ++i )
        result.AddEntry( i->first, MakeStringValue( CUsdValue::KIND_STRING, i->second ) );
    SetField( path, "variantSelection", result );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseVariantSets( const CUsdPath& path, CUsdValue::EListOpSection section )
{GUCEF_TRACE;

    CORE::CString::StringVector names;
    if ( m_stream->Peek().IsIdentifier( "None" ) )
        m_stream->Take();
    else
    if ( !m_values->ParseNameList( names ) )
        return false;
    ApplyStringListOp( path, "variantSetNames", CUsdValue::KIND_STRING, section, names );
    if ( CUsdValue::LISTOP_EXPLICIT == section || CUsdValue::LISTOP_ADDED == section )
    {
        // naming the sets makes them exist, in this order
        for ( size_t i=0; i<names.size(); ++i )
            m_layer->GetOrAddSpec( path.AppendElementToken( "{" + names[ i ] + "=}" ), CUsdSpec::SPECTYPE_VARIANT_SET );
        SetTokenList( path, "variantSetChildren", names );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseSubLayers( const CUsdPath& path )
{GUCEF_TRACE;

    if ( !m_stream->ExpectPunctuation( '[' ) )
        return false;
    CUsdValue paths;
    CUsdValue offsets;
    paths.SetList( CUsdValue::KIND_STRING );
    offsets.SetList( CUsdValue::KIND_LAYER_OFFSET );
    while ( !m_stream->Peek().IsPunctuation( ']' ) )
    {
        const CUsdTextToken& token = m_stream->Peek();
        if ( CUsdTextToken::TYPE_ASSET != token.GetType() )
            return m_stream->Fail( "Expected an asset reference but found " + token.Describe() );
        paths.AddListItem( MakeStringValue( CUsdValue::KIND_STRING, token.GetText() ) );
        m_stream->Take();
        Float64 offset = 0;
        Float64 scale = 1;
        if ( m_stream->Peek().IsPunctuation( '(' ) && !m_values->ParseLayerOffset( offset, scale ) )
            return false;
        CUsdValue layerOffset;
        layerOffset.SetLayerOffset( offset, scale );
        offsets.AddListItem( layerOffset );
        if ( !m_stream->AcceptPunctuation( ',' ) )
            break;
    }
    if ( !m_stream->ExpectPunctuation( ']' ) )
        return false;
    if ( paths.GetListItemCount() > 0 )
    {
        SetField( path, "subLayers", paths );
        SetField( path, "subLayerOffsets", offsets );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseRelocates( EOwner owner, const CUsdPath& path )
{GUCEF_TRACE;

    if ( !m_stream->ExpectPunctuation( '{' ) )
        return false;
    GUCEF::vector< CORE::CString > sources;
    GUCEF::vector< CORE::CString > targets;
    while ( !m_stream->Peek().IsPunctuation( '}' ) )
    {
        const CUsdTextToken& source = m_stream->Peek();
        if ( CUsdTextToken::TYPE_PATH != source.GetType() )
            return m_stream->Fail( "Expected a scene path but found " + source.Describe() );
        // the paths of relocates are absolute: the relative ones start at the prim
        const CORE::CString sourceText = CUsdTextValueParser::MakeAbsolutePath( path, source.GetText() );
        m_stream->Take();
        if ( !m_stream->ExpectPunctuation( ':' ) )
            return false;
        const CUsdTextToken& target = m_stream->Peek();
        if ( CUsdTextToken::TYPE_PATH != target.GetType() )
            return m_stream->Fail( "Expected a scene path but found " + target.Describe() );
        const CORE::CString targetText = CUsdTextValueParser::MakeAbsolutePath( path, target.GetText() );
        m_stream->Take();
        if ( OWNER_LAYER != owner )
        {
            // the relocates of a prim are a map: sorted by source, a source given twice keeps the last target
            size_t at = 0;
            while ( at < sources.size() && sources[ at ] < sourceText )
                ++at;
            if ( at < sources.size() && sources[ at ] == sourceText )
                targets[ at ] = targetText;
            else
            {
                sources.insert( sources.begin() + at, sourceText );
                targets.insert( targets.begin() + at, targetText );
            }
        }
        else
        {
            sources.push_back( sourceText );
            targets.push_back( targetText );
        }
        if ( !m_stream->AcceptPunctuation( ',' ) )
            break;
    }
    if ( !m_stream->ExpectPunctuation( '}' ) )
        return false;
    CUsdValue relocates;
    relocates.SetRelocates();
    for ( size_t i=0; i<sources.size(); ++i )
        relocates.AddRelocate( sources[ i ], targets[ i ] );
    SetField( path, OWNER_LAYER == owner ? "layerRelocates" : "relocates", relocates );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUsdTextReader::ParseSubstitutions( const CUsdPath& path, const CORE::CString& key )
{GUCEF_TRACE;

    if ( !m_stream->ExpectPunctuation( '{' ) )
        return false;
    GUCEF::map< CORE::CString, CORE::CString > entries;
    while ( !m_stream->Peek().IsPunctuation( '}' ) )
    {
        CORE::CString from;
        CORE::CString to;
        if ( !m_stream->TakeString( from ) || !m_stream->ExpectPunctuation( ':' ) || !m_stream->TakeString( to ) )
            return false;
        entries[ from ] = to;
        if ( !m_stream->AcceptPunctuation( ',' ) )
            break;
    }
    if ( !m_stream->ExpectPunctuation( '}' ) )
        return false;
    CUsdValue dictionary;
    dictionary.SetDictionary();
    for ( GUCEF::map< CORE::CString, CORE::CString >::const_iterator i=entries.begin(); i!=entries.end(); ++i )
        dictionary.AddEntry( i->first, MakeStringValue( CUsdValue::KIND_STRING, i->second ) );
    SetField( path, key.C_String(), dictionary );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
