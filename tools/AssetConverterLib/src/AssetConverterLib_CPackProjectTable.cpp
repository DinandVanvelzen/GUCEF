/*
 *  AssetConverterLib: the mapping table of a pack project as CSV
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

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H
#include "AssetConverterLib_CPackProjectTableImport.h"
#define ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H ? */

#ifndef GUCEF_CORE_CCSVTABLECODEC_H
#include "gucefCORE_CCsvTableCodec.h"
#define GUCEF_CORE_CCSVTABLECODEC_H
#endif /* GUCEF_CORE_CCSVTABLECODEC_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDATATABLEBATCH_H
#include "gucefCORE_CDataTableBatch.h"
#define GUCEF_CORE_CDATATABLEBATCH_H
#endif /* GUCEF_CORE_CDATATABLEBATCH_H ? */

#ifndef GUCEF_CORE_CDATATABLEBATCHBUILDER_H
#include "gucefCORE_CDataTableBatchBuilder.h"
#define GUCEF_CORE_CDATATABLEBATCHBUILDER_H
#endif /* GUCEF_CORE_CDATATABLEBATCHBUILDER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#include "CDynamicBufferAccess.h"
#define GUCEF_CORE_CDYNAMICBUFFERACCESS_H
#endif /* GUCEF_CORE_CDYNAMICBUFFERACCESS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECT_H
#include "AssetConverterLib_CPackProject.h"
#define ASSETCONVERTERLIB_CPACKPROJECT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H
#include "AssetConverterLib_CPackProjectTableImport.h"
#define ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTTABLEIMPORT_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#include "AssetConverterLib_CPackProjectPathRules.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPATHRULES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#include "AssetConverterLib_CPackBuildPlan.h"
#define ASSETCONVERTERLIB_CPACKBUILDPLAN_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDPLAN_H ? */

#ifndef ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#include "AssetConverterLib_CIPackBuildSourceResolver.h"
#define ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H
#endif /* ASSETCONVERTERLIB_CIPACKBUILDSOURCERESOLVER_H ? */

#include "AssetConverterLib_CPackProjectTable.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

namespace {

const char* const Columns[] = { "AssetType", "TargetFormat", "PackPath", "SourcePath", "Pack", "Variants", "ItemId", "Required", "Usage", "Notes", "OriginalPath", "Status" };

enum EColumn
{
    COLUMN_ASSETTYPE = 0,
    COLUMN_TARGETFORMAT,
    COLUMN_PACKPATH,
    COLUMN_SOURCEPATH,
    COLUMN_PACK,
    COLUMN_VARIANTS,
    COLUMN_ITEMID,
    COLUMN_REQUIRED,
    COLUMN_USAGE,
    COLUMN_NOTES,
    COLUMN_ORIGINALPATH,
    COLUMN_STATUS,

    COLUMN_COUNT,
    COLUMN_IMPORT_COUNT = COLUMN_NOTES + 1
};

/** the format text of a placement that leaves an item out of its variants */
const char* const FormatExclude = "exclude";

/** the pack that an import makes for a project without one */
const char* const DefaultPackId = "base";

typedef GUCEF::vector< CORE::CString::StringVector > TRowVector;

/*-------------------------------------------------------------------------*/

/** A line of the table, checked */
class CTableLine
{
    public:

    const CORE::CString& GetCell( size_t index ) const { return m_cells[ index ]; }
    CORE::CString& GetCell( size_t index ) { return m_cells[ index ]; }

    UInt32 GetLine( void ) const { return m_line; }
    void SetLine( UInt32 value ) { m_line = value; }

    /** Position of its item in the project */
    size_t GetItem( void ) const { return m_item; }
    void SetItem( size_t value ) { m_item = value; }

    /** Position of its placement in the item, -1 for none */
    Int32 GetPlacement( void ) const { return m_placement; }
    void SetPlacement( Int32 value ) { m_placement = value; }

    CTableLine( void )
        : m_line( 0 )
        , m_item( 0 )
        , m_placement( -1 )
    {GUCEF_TRACE;

    }

    private:

    CORE::CString m_cells[ COLUMN_COUNT ];
    UInt32 m_line;
    size_t m_item;
    Int32 m_placement;
};

typedef GUCEF::vector< CTableLine > TTableLineVector;

/*-------------------------------------------------------------------------*/

void
AddLineProblem( TPackProjectProblemVector& problems, EPackProblemSeverity severity, const CORE::CString& code, const CORE::CString& text, UInt32 line, const CORE::CString& itemId = CORE::CString::Empty )
{GUCEF_TRACE;

    CPackProjectProblem problem = CPackProjectProblem::Make( severity, code, text, itemId );
    problem.SetPlace( "line " + CORE::UInt32ToString( line ) );
    problems.push_back( problem );
}

/*-------------------------------------------------------------------------*/

/** The line each record of the text starts on; 'blank' tells for each whether there is nothing on it */
void
FindRecords( const CORE::CString& text, GUCEF::vector< UInt32 >& lines, GUCEF::vector< bool >& blank )
{GUCEF_TRACE;

    const char* c = text.C_String();
    const UInt32 size = text.ByteSize() > 0 ? text.ByteSize()-1 : 0;
    UInt32 line = 1;
    UInt32 i = 0;
    if ( size >= 3 && 0 == memcmp( c, "\xEF\xBB\xBF", 3 ) )
        i = 3;
    while ( i < size )
    {
        const UInt32 start = i;
        lines.push_back( line );
        bool quoted = false;
        bool fieldStart = true;
        for ( ; i<size; ++i )
        {
            if ( '\n' == c[ i ] || ( '\r' == c[ i ] && ( i+1 >= size || '\n' != c[ i+1 ] ) ) )
            {
                ++line;
                if ( !quoted )
                    break;
                continue;
            }
            if ( '\r' == c[ i ] && !quoted )
                continue;
            if ( quoted )
            {
                if ( '"' == c[ i ] )
                {
                    if ( i+1 < size && '"' == c[ i+1 ] )
                        ++i;
                    else
                        quoted = false;
                }
                continue;
            }
            if ( '"' == c[ i ] && fieldStart )
                quoted = true;
            fieldStart = ',' == c[ i ];
        }
        blank.push_back( i == start || ( i == start+1 && '\r' == c[ start ] ) );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

/** The names of the header and the cells of the records as texts, whatever they look like */
bool
ReadCsv( const CORE::CString& csvText, CORE::CString::StringVector& names, TRowVector& rows, CORE::CString& error )
{GUCEF_TRACE;

    const UInt32 size = csvText.ByteSize() > 0 ? csvText.ByteSize()-1 : 0;
    if ( 0 == size )
    {
        error = "The table is empty";
        return false;
    }
    CORE::CDynamicBuffer buffer( size, true );
    buffer.CopyFrom( size, csvText.C_String() );
    buffer.SetDataSize( size );
    CORE::CDynamicBufferAccess* memory = GUCEF_NEW CORE::CDynamicBufferAccess( &buffer, false );
    const CORE::IOAccessPtr source = memory->CreateSharedPtr();

    CORE::CValueList options;
    options.SetAllowMultipleValues( true );
    options.Set( "delimiter", CORE::CVariant( CORE::CString( "," ) ) );
    options.Set( "hasHeader", CORE::CVariant( CORE::CString( "true" ) ) );
    options.Set( "allowMissingFields", CORE::CVariant( CORE::CString( "true" ) ) );
    options.Set( "trimWhitespace", CORE::CVariant( CORE::CString( "false" ) ) );

    // first the names of the columns, then the records with every column as text
    CORE::CCsvTableCodec codec;
    CORE::CITableFileMetaDataPtr metaData;
    CORE::IOAccessPtr mutableSource = source;
    if ( CORE::DATATABLE_STATUS_OK != codec.ReadMetaData( *mutableSource, options, metaData, error ) || metaData.IsNULL() || metaData->GetSchema().IsNULL() )
        return false;
    CORE::CDataTableSchema schema;
    const CORE::CDataTableSchema& found = *metaData->GetSchema();
    for ( UInt32 i=0; i<found.GetColumnCount(); ++i )
    {
        names.push_back( found.GetColumn( i ).name );
        if ( !schema.AddColumn( CORE::CDataTableColumnDef( found.GetColumn( i ).name, CORE::DATATABLE_TYPE_UTF8, true ) ) )
        {
            error = "The header has a column without a name or two columns with one name";
            return false;
        }
    }
    CORE::CCsvTableCodec::SetSchemaOption( options, schema );
    mutableSource->Setpos( 0 );

    CORE::CITableReaderPtr reader;
    if ( CORE::DATATABLE_STATUS_OK != codec.CreateReader( source, CORE::CITableFileMetaDataPtr(), options, reader, error ) )
        return false;
    CORE::CDataTableReadRequest request;
    if ( CORE::DATATABLE_STATUS_OK != reader->OpenRowGroup( 0, request ) )
    {
        error = reader->GetLastErrorMessage();
        return false;
    }
    for ( ;; )
    {
        CORE::CDataTableBatchPtr batch;
        const CORE::TDataTableStatus status = reader->ReadNextBatch( batch );
        if ( CORE::DATATABLE_STATUS_END == status )
            return true;
        if ( CORE::DATATABLE_STATUS_OK != status )
        {
            error = reader->GetLastErrorMessage();
            return false;
        }
        for ( UInt32 row=0; row<batch->GetRowCount(); ++row )
        {
            CORE::CString::StringVector cells;
            for ( UInt32 column=0; column<batch->GetColumnCount(); ++column )
            {
                CORE::CVariant value;
                batch->GetValue( row, column, value, false );
                cells.push_back( value.IsInitialized() && !value.IsNULL() ? value.AsString() : CORE::CString::Empty );
            }
            rows.push_back( cells );
        }
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeSourcePath( const CPackProjectLink& link )
{GUCEF_TRACE;

    if ( !link.IsLinked() )
        return link.GetUnresolvedPath();
    CORE::CString path = link.GetPickedPath();
    if ( path.IsNULLOrEmpty() )
        path = link.GetSourcePack().IsNULLOrEmpty() ? link.GetAssetPath() : link.GetSourcePack() + "/" + link.GetAssetPath();
    return link.GetMount().IsNULLOrEmpty() ? path : link.GetMount() + "/" + path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakeSelectorText( const CORE::CString& selector )
{GUCEF_TRACE;

    const CORE::CString::StringVector terms = selector.ParseElements( ' ', false );
    CORE::CString text;
    for ( size_t i=0; i<terms.size(); ++i )
    {
        if ( i > 0 )
            text += " ";
        text += terms[ i ];
    }
    return text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
MakePlacementKey( const CORE::CString& packId, const CORE::CString& path, const CORE::CString& variants )
{GUCEF_TRACE;

    return packId + "\n" + path + "\n" + MakeSelectorText( variants );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ItemText( const CPackProjectItem& item )
{GUCEF_TRACE;

    CORE::CDataNode node;
    CORE::CDataNodeSerializableSettings settings;
    item.Serialize( node, settings );
    return CCanonicalJson::ToJson( node );
}

/*-------------------------------------------------------------------------*/

/** The one value that the lines of an item give in a column; false with the two lines when they differ */
bool
CollectCell( const TTableLineVector& lines, const GUCEF::vector< size_t >& group, UInt32 column, CORE::CString& value, TPackProjectProblemVector& problems, const CORE::CString& itemId )
{GUCEF_TRACE;

    UInt32 from = 0;
    value.Clear();
    for ( size_t i=0; i<group.size(); ++i )
    {
        const CTableLine& line = lines[ group[ i ] ];
        const CORE::CString& cell = line.GetCell( column );
        if ( cell.IsNULLOrEmpty() )
            continue;
        if ( value.IsNULLOrEmpty() )
        {
            value = cell;
            from = line.GetLine();
        }
        else
        if ( value != cell )
        {
            AddLineProblem( problems, PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeSchema,
                            CORE::CString( "The lines " ) + CORE::UInt32ToString( from ) + " and " + CORE::UInt32ToString( line.GetLine() ) + " give the item \"" + itemId + "\" two values of " + Columns[ column ], line.GetLine(), itemId );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Takes the source of the table: traced when the resolver knows it, kept as text when not */
void
SetSource( const CPackProject& project, const CORE::CString& sourcePath, CIPackBuildSourceResolver* resolver, CPackProjectItem& item, UInt32 line, TPackProjectProblemVector& problems )
{GUCEF_TRACE;

    // "<mount>/<path>" or "<mount>:/<path>"
    CORE::CString mount;
    CORE::CString path = sourcePath;
    const CORE::CString::StringVector parts = sourcePath.ParseElements( '/', true );
    if ( parts.size() > 1 )
    {
        CORE::CString head = parts[ 0 ];
        const bool colon = head.Length() > 1 && ':' == head.C_String()[ head.ByteSize()-2 ];
        if ( colon )
            head = head.ReplaceSubstr( ":", "" );
        for ( size_t i=0; i<project.GetMounts().size(); ++i )
        {
            if ( project.GetMounts()[ i ].GetName() == head )
            {
                mount = head;
                path = CORE::CString( sourcePath.C_String() + parts[ 0 ].ByteSize() );
                break;
            }
        }
    }

    CORE::CString reason = mount.IsNULLOrEmpty() ? CORE::CString( "it does not start with the name of a mount of the project" ) : CORE::CString( "there is nothing to trace it with here" );
    if ( !mount.IsNULLOrEmpty() && GUCEF_NULL != resolver )
    {
        CPackProjectLink link;
        if ( resolver->Trace( mount, path, false, link, reason ) && link.IsLinked() )
        {
            item.SetLink( link );
            return;
        }
    }
    item.SetLink( CPackProjectLink() );
    item.GetLink().SetUnresolvedPath( sourcePath );
    AddLineProblem( problems, GUCEF_NULL != resolver ? PACKPROBLEMSEVERITY_WARNING : PACKPROBLEMSEVERITY_NOTE, CPackProjectProblem::CodeItemUnavailable,
                    "The source \"" + sourcePath + "\" is kept as text: " + reason, line, item.GetId() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CPackProjectTable::GetColumnNames( CORE::CString::StringVector& names, bool forExport )
{GUCEF_TRACE;

    names.clear();
    const UInt32 count = forExport ? (UInt32) COLUMN_COUNT : (UInt32) COLUMN_IMPORT_COUNT;
    for ( UInt32 i=0; i<count; ++i )
        names.push_back( Columns[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectTable::Import( const CORE::CString& csvText, EPackTableImportMode mode, CIPackBuildSourceResolver* resolver, CPackProject& project, CPackProjectTableImport& result )
{GUCEF_TRACE;

    result = CPackProjectTableImport();

    CORE::CString::StringVector names;
    TRowVector rows;
    CORE::CString error;
    if ( !ReadCsv( csvText, names, rows, error ) )
    {
        AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeUnreadable, "The table cannot be read: " + error, 1 );
        return false;
    }

    // the columns
    Int32 columnOf[ COLUMN_COUNT ];
    for ( UInt32 i=0; i<COLUMN_COUNT; ++i )
        columnOf[ i ] = -1;
    for ( size_t n=0; n<names.size(); ++n )
    {
        const CORE::CString wanted = names[ n ].Lowercase();
        UInt32 c = 0;
        while ( c < COLUMN_COUNT && wanted != CORE::CString( Columns[ c ] ).Lowercase() )
            ++c;
        if ( c == COLUMN_COUNT )
        {
            result.GetUnknownColumns().push_back( names[ n ] );
            AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_WARNING, CPackProjectProblem::CodeSchema, "The column \"" + names[ n ] + "\" is not known and is not read", 1 );
        }
        else
        if ( columnOf[ c ] >= 0 )
            AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeSchema, "The column \"" + names[ n ] + "\" is there twice", 1 );
        else
            columnOf[ c ] = (Int32) n;
    }
    if ( columnOf[ COLUMN_ASSETTYPE ] < 0 || columnOf[ COLUMN_PACKPATH ] < 0 )
    {
        AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeSchema, "The table needs the columns AssetType and PackPath", 1 );
        return false;
    }

    // the line of each record; the first record is the header
    GUCEF::vector< UInt32 > recordLines;
    GUCEF::vector< bool > recordBlank;
    FindRecords( csvText, recordLines, recordBlank );
    if ( recordLines.size() != rows.size() + 1 )
    {
        GUCEF::vector< UInt32 > filled;
        for ( size_t i=0; i<recordLines.size(); ++i )
            if ( !recordBlank[ i ] )
                filled.push_back( recordLines[ i ] );
        recordLines.swap( filled );
    }

    CPackProject working = project;
    bool madePack = false;

    // the lines
    TTableLineVector lines;
    lines.reserve( rows.size() );
    GUCEF::map< CORE::CString, UInt32 > places;
    for ( size_t r=0; r<rows.size(); ++r )
    {
        CTableLine line;
        line.SetLine( r+1 < recordLines.size() ? recordLines[ r+1 ] : (UInt32) r+2 );
        bool empty = true;
        for ( UInt32 c=0; c<COLUMN_COUNT; ++c )
        {
            if ( columnOf[ c ] >= 0 && columnOf[ c ] < (Int32) rows[ r ].size() )
                line.GetCell( c ) = rows[ r ][ columnOf[ c ] ];
            empty = empty && line.GetCell( c ).IsNULLOrEmpty();
        }
        if ( empty )
            continue;

        if ( line.GetCell( COLUMN_ASSETTYPE ).IsNULLOrEmpty() )
            AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeSchema, "The line has no AssetType", line.GetLine() );

        const CORE::CString required = line.GetCell( COLUMN_REQUIRED ).Lowercase();
        if ( required == "true" )
            line.GetCell( COLUMN_REQUIRED ) = "yes";
        else
        if ( required == "false" )
            line.GetCell( COLUMN_REQUIRED ) = "no";
        else
        if ( required.IsNULLOrEmpty() || required == "yes" || required == "no" )
            line.GetCell( COLUMN_REQUIRED ) = required;
        else
            AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeSchema, "Required is \"yes\" or \"no\", not \"" + line.GetCell( COLUMN_REQUIRED ) + "\"", line.GetLine() );

        const CORE::CString& usage = line.GetCell( COLUMN_USAGE );
        if ( !usage.IsNULLOrEmpty() && usage != "ui" && usage != "normalmap" && usage != "music" && usage != "effect" && usage != "speech" )
            AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeSchema, "\"" + usage + "\" is not a usage", line.GetLine() );

        // a line without a path is an item without a place
        if ( line.GetCell( COLUMN_PACKPATH ).IsNULLOrEmpty() )
        {
            if ( line.GetCell( COLUMN_ITEMID ).IsNULLOrEmpty() )
                AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodePath, "The line has no PackPath", line.GetLine() );
            lines.push_back( line );
            continue;
        }

        CORE::CString normalised;
        if ( CPackProjectPathRules::Normalise( line.GetCell( COLUMN_PACKPATH ), normalised ) )
            line.GetCell( COLUMN_PACKPATH ) = normalised;
        else
        {
            CORE::CString reason;
            CPackProjectPathRules::IsValid( line.GetCell( COLUMN_PACKPATH ), reason );
            AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodePath, reason, line.GetLine() );
        }

        if ( line.GetCell( COLUMN_PACK ).IsNULLOrEmpty() )
        {
            if ( working.GetPacks().empty() )
            {
                CPackProjectPack pack;
                pack.SetId( DefaultPackId );
                working.GetPacks().push_back( pack );
                madePack = true;
            }
            line.GetCell( COLUMN_PACK ) = working.GetPacks()[ 0 ].GetId();
        }
        else
        if ( GUCEF_NULL == working.FindPack( line.GetCell( COLUMN_PACK ) ) )
            AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeUnknownId, "There is no pack \"" + line.GetCell( COLUMN_PACK ) + "\"", line.GetLine() );

        line.GetCell( COLUMN_VARIANTS ) = MakeSelectorText( line.GetCell( COLUMN_VARIANTS ) );
        if ( !CPackProjectVariantSelector::IsValid( line.GetCell( COLUMN_VARIANTS ) ) )
            AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeSchema, "\"" + line.GetCell( COLUMN_VARIANTS ) + "\" is not a selector of variants", line.GetLine() );

        const CORE::CString key = MakePlacementKey( line.GetCell( COLUMN_PACK ), line.GetCell( COLUMN_PACKPATH ), line.GetCell( COLUMN_VARIANTS ) );
        const std::pair< GUCEF::map< CORE::CString, UInt32 >::iterator, bool > added = places.insert( std::pair< const CORE::CString, UInt32 >( key, line.GetLine() ) );
        if ( !added.second )
            AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_ERROR, CPackProjectProblem::CodeDuplicateId,
                            CORE::CString( "The lines " ) + CORE::UInt32ToString( (*added.first).second ) + " and " + CORE::UInt32ToString( line.GetLine() ) + " give one place: " + line.GetCell( COLUMN_PACKPATH ), line.GetLine() );
        lines.push_back( line );
    }
    if ( 0 != CPackProjectProblem::CountErrors( result.GetProblems() ) )
        return false;
    if ( madePack )
        AddLineProblem( result.GetProblems(), PACKPROBLEMSEVERITY_NOTE, CPackProjectProblem::CodeUnknownId, CORE::CString( "The project had no pack: \"" ) + DefaultPackId + "\" was made", 1 );

    // the item of each line: by its id, else by its place, else a new one
    const size_t originalCount = working.GetItems().size();
    GUCEF::map< CORE::CString, size_t > itemById;
    GUCEF::map< CORE::CString, size_t > itemByPlace;
    for ( size_t i=0; i<originalCount; ++i )
    {
        const CPackProjectItem& item = working.GetItems()[ i ];
        itemById[ item.GetId() ] = i;
        for ( size_t p=0; p<item.GetPlacements().size(); ++p )
            itemByPlace.insert( std::pair< const CORE::CString, size_t >( MakePlacementKey( item.GetPlacements()[ p ].GetPackId(), item.GetPlacements()[ p ].GetPath(), item.GetPlacements()[ p ].GetVariants().GetText() ), i ) );
    }
    GUCEF::set< CORE::CString > givenIds;
    for ( size_t l=0; l<lines.size(); ++l )
        if ( !lines[ l ].GetCell( COLUMN_ITEMID ).IsNULLOrEmpty() )
            givenIds.insert( lines[ l ].GetCell( COLUMN_ITEMID ) );

    GUCEF::map< size_t, GUCEF::vector< size_t > > groups;
    for ( size_t l=0; l<lines.size(); ++l )
    {
        CTableLine& line = lines[ l ];
        CORE::CString id = line.GetCell( COLUMN_ITEMID );
        bool found = false;
        if ( !id.IsNULLOrEmpty() )
        {
            GUCEF::map< CORE::CString, size_t >::const_iterator i = itemById.find( id );
            if ( itemById.end() != i )
            {
                line.SetItem( (*i).second );
                found = true;
            }
        }
        else
        {
            GUCEF::map< CORE::CString, size_t >::const_iterator i = itemByPlace.find( MakePlacementKey( line.GetCell( COLUMN_PACK ), line.GetCell( COLUMN_PACKPATH ), line.GetCell( COLUMN_VARIANTS ) ) );
            if ( itemByPlace.end() != i )
            {
                line.SetItem( (*i).second );
                found = true;
            }
            else
            {
                const CORE::CString base = CPackProjectPathRules::MakeItemId( line.GetCell( COLUMN_PACKPATH ) );
                id = base;
                for ( UInt32 n=2; itemById.end() != itemById.find( id ) || givenIds.end() != givenIds.find( id ); ++n )
                    id = base + "-" + CORE::UInt32ToString( n );
            }
        }
        if ( !found )
        {
            CPackProjectItem item;
            item.SetId( id );
            line.SetItem( working.GetItems().size() );
            itemById[ id ] = line.GetItem();
            working.GetItems().push_back( item );
        }
        groups[ line.GetItem() ].push_back( l );
    }

    // apply the lines of each item
    const bool replace = PACKTABLEIMPORTMODE_REPLACE == mode;
    GUCEF::map< size_t, GUCEF::vector< size_t > >::const_iterator g = groups.begin();
    for ( ; g != groups.end(); ++g )
    {
        CPackProjectItem& item = working.GetItems()[ (*g).first ];
        const GUCEF::vector< size_t >& group = (*g).second;
        const bool isNew = (*g).first >= originalCount;
        const CORE::CString before = isNew ? CORE::CString::Empty : ItemText( item );

        CORE::CString type;
        CORE::CString required;
        CORE::CString usage;
        CORE::CString notes;
        CORE::CString source;
        CollectCell( lines, group, COLUMN_ASSETTYPE, type, result.GetProblems(), item.GetId() );
        CollectCell( lines, group, COLUMN_REQUIRED, required, result.GetProblems(), item.GetId() );
        CollectCell( lines, group, COLUMN_USAGE, usage, result.GetProblems(), item.GetId() );
        CollectCell( lines, group, COLUMN_NOTES, notes, result.GetProblems(), item.GetId() );
        CollectCell( lines, group, COLUMN_SOURCEPATH, source, result.GetProblems(), item.GetId() );

        // an empty cell clears nothing in a merge; a column that the table does not have changes nothing in either mode
        item.SetType( type );
        if ( !required.IsNULLOrEmpty() )
            item.SetIsRequired( required == "yes" );
        else
        if ( replace && columnOf[ COLUMN_REQUIRED ] >= 0 )
            item.SetIsRequired( true );
        if ( !usage.IsNULLOrEmpty() || ( replace && columnOf[ COLUMN_USAGE ] >= 0 ) )
            item.SetUsage( usage );
        if ( !notes.IsNULLOrEmpty() || ( replace && columnOf[ COLUMN_NOTES ] >= 0 ) )
            item.SetNotes( notes );
        if ( !source.IsNULLOrEmpty() )
        {
            if ( source != MakeSourcePath( item.GetLink() ) )
                SetSource( working, source, resolver, item, lines[ group[ 0 ] ].GetLine(), result.GetProblems() );
        }
        else
        if ( replace && columnOf[ COLUMN_SOURCEPATH ] >= 0 )
            item.SetLink( CPackProjectLink() );

        // the placements: first those that are there as they are, then a changed path, then new ones
        GUCEF::set< size_t > claimed;
        GUCEF::map< CORE::CString, size_t > exact;
        for ( size_t p=0; p<item.GetPlacements().size(); ++p )
            exact.insert( std::pair< const CORE::CString, size_t >( MakePlacementKey( item.GetPlacements()[ p ].GetPackId(), item.GetPlacements()[ p ].GetPath(), item.GetPlacements()[ p ].GetVariants().GetText() ), p ) );
        for ( size_t n=0; n<group.size(); ++n )
        {
            CTableLine& line = lines[ group[ n ] ];
            if ( line.GetCell( COLUMN_PACKPATH ).IsNULLOrEmpty() )
                continue;
            GUCEF::map< CORE::CString, size_t >::const_iterator i = exact.find( MakePlacementKey( line.GetCell( COLUMN_PACK ), line.GetCell( COLUMN_PACKPATH ), line.GetCell( COLUMN_VARIANTS ) ) );
            if ( exact.end() != i )
            {
                line.SetPlacement( (Int32) (*i).second );
                claimed.insert( (*i).second );
            }
        }
        const size_t placementCount = item.GetPlacements().size();
        for ( size_t n=0; n<group.size(); ++n )
        {
            CTableLine& line = lines[ group[ n ] ];
            if ( line.GetCell( COLUMN_PACKPATH ).IsNULLOrEmpty() )
                continue;
            const CORE::CString& format = line.GetCell( COLUMN_TARGETFORMAT );
            const bool exclude = format.Lowercase() == FormatExclude;
            if ( line.GetPlacement() < 0 )
            {
                for ( size_t p=0; p<placementCount && line.GetPlacement() < 0; ++p )
                {
                    if ( claimed.end() == claimed.find( p ) && item.GetPlacements()[ p ].GetPackId() == line.GetCell( COLUMN_PACK ) &&
                         MakeSelectorText( item.GetPlacements()[ p ].GetVariants().GetText() ) == line.GetCell( COLUMN_VARIANTS ) )
                    {
                        line.SetPlacement( (Int32) p );
                        claimed.insert( p );
                        item.GetPlacements()[ p ].SetPath( line.GetCell( COLUMN_PACKPATH ) );
                    }
                }
            }
            if ( line.GetPlacement() < 0 )
            {
                CPackProjectPlacement placement;
                placement.SetPackId( line.GetCell( COLUMN_PACK ) );
                placement.SetPath( line.GetCell( COLUMN_PACKPATH ) );
                placement.GetVariants().SetText( line.GetCell( COLUMN_VARIANTS ) );
                placement.SetFormat( exclude ? CORE::CString::Empty : CPackProjectPlacement::FormatAuto );
                line.SetPlacement( (Int32) item.GetPlacements().size() );
                item.GetPlacements().push_back( placement );
            }
            CPackProjectPlacement& placement = item.GetPlacements()[ line.GetPlacement() ];
            if ( exclude )
                placement.SetIsExcluded( true );
            else
            if ( !format.IsNULLOrEmpty() )
            {
                placement.SetFormat( format );
                placement.SetIsExcluded( false );
            }
            else
            if ( replace && columnOf[ COLUMN_TARGETFORMAT ] >= 0 )
            {
                placement.SetFormat( CPackProjectPlacement::FormatAuto );
                placement.SetIsExcluded( false );
            }
        }
        if ( replace )
        {
            TPackProjectPlacementVector kept;
            GUCEF::set< size_t > listed;
            for ( size_t n=0; n<group.size(); ++n )
                if ( lines[ group[ n ] ].GetPlacement() >= 0 )
                    listed.insert( (size_t) lines[ group[ n ] ].GetPlacement() );
            for ( size_t p=0; p<item.GetPlacements().size(); ++p )
                if ( listed.end() != listed.find( p ) )
                    kept.push_back( item.GetPlacements()[ p ] );
            item.SetPlacements( kept );
        }

        if ( isNew )
            result.GetAddedItems().push_back( item.GetId() );
        else
        if ( ItemText( item ) != before )
            result.GetChangedItems().push_back( item.GetId() );
    }

    // the items the table does not have
    TPackProjectItemVector items;
    items.reserve( working.GetItems().size() );
    for ( size_t i=0; i<working.GetItems().size(); ++i )
    {
        if ( i < originalCount && groups.end() == groups.find( i ) )
        {
            if ( replace )
            {
                result.GetRemovedItems().push_back( working.GetItems()[ i ].GetId() );
                continue;
            }
            result.GetMissingItems().push_back( working.GetItems()[ i ].GetId() );
        }
        items.push_back( working.GetItems()[ i ] );
    }
    working.GetItems().swap( items );

    if ( 0 != CPackProjectProblem::CountErrors( result.GetProblems() ) )
        return false;
    project = working;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackProjectTable::Export( const CPackProject& project, const CPackBuildPlan* plan, CORE::CString& csvText )
{GUCEF_TRACE;

    csvText.Clear();

    CORE::CDataTableSchema columns;
    for ( UInt32 i=0; i<COLUMN_COUNT; ++i )
        columns.AddColumn( CORE::CDataTableColumnDef( Columns[ i ], CORE::DATATABLE_TYPE_UTF8, true ) );
    const CORE::CDataTableSchemaPtr schema = CORE::CreateDataTableSchemaPtr( columns );
    CORE::CDataTableBatchBuilder builder( schema, CORE::CCoreGlobal::Instance()->GetDataTableBufferPool() );

    for ( size_t i=0; i<project.GetItems().size(); ++i )
    {
        const CPackProjectItem& item = project.GetItems()[ i ];
        CORE::CString status = item.GetLink().IsLinked() ? PackItemStatusToString( PACKITEMSTATUS_LINKED ) : PackItemStatusToString( PACKITEMSTATUS_OPEN );
        if ( GUCEF_NULL != plan )
        {
            const CORE::CString planned = CPackProject::ReadText( plan->GetItemStates(), item.GetId() );
            if ( !planned.IsNULLOrEmpty() )
                status = planned;
        }

        // an item without a place has a line of its own
        const size_t count = item.GetPlacements().empty() ? 1 : item.GetPlacements().size();
        for ( size_t p=0; p<count; ++p )
        {
            CORE::CString cells[ COLUMN_COUNT ];
            cells[ COLUMN_ASSETTYPE ] = item.GetType();
            cells[ COLUMN_SOURCEPATH ] = MakeSourcePath( item.GetLink() );
            cells[ COLUMN_ITEMID ] = item.GetId();
            cells[ COLUMN_REQUIRED ] = item.IsRequired() ? "yes" : "no";
            cells[ COLUMN_USAGE ] = item.GetUsage();
            cells[ COLUMN_NOTES ] = item.GetNotes();
            if ( item.GetLink().IsLinked() )
                cells[ COLUMN_ORIGINALPATH ] = ( item.GetLink().GetMount().IsNULLOrEmpty() ? CORE::CString::Empty : item.GetLink().GetMount() + "/" ) +
                                               ( item.GetLink().GetSourcePack().IsNULLOrEmpty() ? CORE::CString::Empty : item.GetLink().GetSourcePack() + "/" ) + item.GetLink().GetAssetPath();
            cells[ COLUMN_STATUS ] = status;
            if ( p < item.GetPlacements().size() )
            {
                const CPackProjectPlacement& placement = item.GetPlacements()[ p ];
                cells[ COLUMN_TARGETFORMAT ] = placement.IsExcluded() ? CORE::CString( FormatExclude ) : placement.GetFormat();
                cells[ COLUMN_PACKPATH ] = placement.GetPath();
                cells[ COLUMN_PACK ] = placement.GetPackId();
                cells[ COLUMN_VARIANTS ] = placement.GetVariants().GetText();
            }
            for ( UInt32 c=0; c<COLUMN_COUNT; ++c )
                if ( !builder.GetColumn( c ).AppendString( cells[ c ] ) )
                    return false;
        }
    }

    CORE::CDataTableBatchPtr batch;
    CORE::CString error;
    if ( CORE::DATATABLE_STATUS_OK != builder.Build( batch, error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackProjectTable: Cannot make the rows: " << error );
        return false;
    }

    CORE::CDynamicBuffer buffer( 4096, true );
    buffer.SetDataSize( 0 );
    CORE::CDynamicBufferAccess* memory = GUCEF_NEW CORE::CDynamicBufferAccess( &buffer, false );
    const CORE::IOAccessPtr destination = memory->CreateSharedPtr();

    CORE::CDataTableWriterOptions options;
    options.codecOptions.SetAllowMultipleValues( true );
    options.codecOptions.Set( "lineEnd", CORE::CVariant( CORE::CString( "lf" ) ) );
    options.codecOptions.Set( "header", CORE::CVariant( CORE::CString( "true" ) ) );

    CORE::CCsvTableCodec codec;
    CORE::CITableWriterPtr writer;
    CORE::CDataTableFileSummary summary;
    if ( CORE::DATATABLE_STATUS_OK != codec.CreateWriter( destination, schema, options, writer, error ) ||
         CORE::DATATABLE_STATUS_OK != writer->WriteBatch( *batch ) ||
         CORE::DATATABLE_STATUS_OK != writer->Finish( summary ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PackProjectTable: Cannot write the table: " << ( writer.IsNULL() ? error : writer->GetLastErrorMessage() ) );
        return false;
    }
    const UInt32 size = buffer.GetDataSize();
    const char* bytes = static_cast< const char* >( buffer.GetConstBufferPtr() );
    GUCEF::vector< char > text( bytes, bytes + size );
    text.push_back( '\0' );
    csvText = CORE::CString( &text[ 0 ], (UInt32) text.size(), true );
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
