/*
 *  AssetWorkbenchLib: the asset sources of the workbench: online stores, the primary store and the transfers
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_ASSETSTORE_ETYPES_H
#include "gucefASSETSTORE_ETypes.h"
#define GUCEF_ASSETSTORE_ETYPES_H
#endif /* GUCEF_ASSETSTORE_ETYPES_H ? */

#ifndef GUCEF_WEB_CHTMLTEXTEXTRACTOR_H
#include "gucefWEB_CHtmlTextExtractor.h"
#define GUCEF_WEB_CHTMLTEXTEXTRACTOR_H
#endif /* GUCEF_WEB_CHTMLTEXTEXTRACTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETSTOREINSPECTORDATA_H
#include "AssetWorkbenchLib_CAssetStoreInspectorData.h"
#define ASSETWORKBENCHLIB_CASSETSTOREINSPECTORDATA_H
#endif /* ASSETWORKBENCHLIB_CASSETSTOREINSPECTORDATA_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/


namespace {

CORE::CString
Join( const CORE::CString::StringSet& values )
{
    CORE::CString text;
    for ( CORE::CString::StringSet::const_iterator i = values.begin(); i != values.end(); ++i )
        text += ( text.IsNULLOrEmpty() ? "" : ", " ) + *i;
    return text;
}

CORE::CString
Join( const CORE::CString::StringVector& values )
{
    return CORE::CString().Combine( values, ',' ).ReplaceSubstr( ",", ", " );
}

/**
 *  The description of a store as readable text (stores give HTML; a catalogue of an older service may still hold it), with the
 *  links of it in a group "Links" of their own: the address of the page of the item is the base of relative links
 */
void
AddDescription( CORE::CDataNode& node, const CORE::CString& description, const CORE::CString& pageAddress )
{
    if ( description.IsNULLOrEmpty() )
        return;
    WEB::CHtmlTextExtractor::TLinkVector links;
    CORE::CUri page;
    const bool havePage = !pageAddress.IsNULLOrEmpty() && page.ParseUriInStringForm( pageAddress );
    node.SetAttribute( "Description", WEB::CHtmlTextExtractor::ToPlainTextIfHtml( description, &links, false, havePage ? &page : GUCEF_NULL ) );
    if ( links.empty() )
        return;
    CORE::CDataNode* group = node.AddChild( "Links" );
    for ( size_t i=0; i<links.size(); ++i )
    {
        // two links with the same text are both listed
        CORE::CString name = links[ i ].text;
        if ( group->IsAttribute( name ) )
            name += " (" + CORE::UInt32ToString( (UInt32) i + 1 ) + ")";
        group->SetAttribute( name, links[ i ].address );
    }
}

void
AddNumber( CORE::CDataNode& node, const char* name, Int64 value )
{
    if ( value >= 0 )
        node.SetAttribute( name, CORE::Int64ToString( value ) );
}

}

/*-------------------------------------------------------------------------*/

void
CAssetStoreInspectorData::DescribeRestriction( const CORE::CString& flag, CORE::CString& subject, CORE::CString& statement )
{GUCEF_TRACE;

    if ( ASSETSTORE::CAssetLicence::NoMachineLearning == flag )
    {
        subject = "Machine learning";
        statement = "not allowed";
    }
    else
    if ( ASSETSTORE::CAssetLicence::AttributionRequired == flag )
    {
        subject = "Attribution";
        statement = "required";
    }
    else
    if ( ASSETSTORE::CAssetLicence::NoCommercialUse == flag )
    {
        subject = "Commercial use";
        statement = "not allowed";
    }
    else
    if ( ASSETSTORE::CAssetLicence::NoRedistribution == flag )
    {
        subject = "Redistribution of the files";
        statement = "not allowed";
    }
    else
    if ( ASSETSTORE::CAssetLicence::EditorialOnly == flag )
    {
        subject = "Editorial use only";
        statement = "yes";
    }
    else
    {
        subject = flag;
        statement = "restricted";
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetStoreInspectorData::DescribeRestrictions( const CORE::CString::StringSet& flags )
{GUCEF_TRACE;

    if ( flags.empty() )
        return "none";
    CORE::CString text;
    for ( CORE::CString::StringSet::const_iterator i = flags.begin(); i != flags.end(); ++i )
    {
        CORE::CString subject, statement;
        DescribeRestriction( *i, subject, statement );
        text += ( text.IsNULLOrEmpty() ? "" : "; " ) + subject + " " + statement;
    }
    return text;
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreInspectorData::FillLicence( const ASSETSTORE::CAssetLicence& licence, CORE::CDataNode& node )
{GUCEF_TRACE;

    CORE::CDataNode* child = node.AddChild( "Licence" );
    child->SetAttribute( "Name", licence.m_name.IsNULLOrEmpty() ? CORE::CString( "unknown" ) : licence.m_name );
    child->SetAttribute( "Class", licence.m_licenceClass.IsNULLOrEmpty() ? CORE::CString( "unknown" ) : licence.m_licenceClass );
    if ( !licence.m_url.IsNULLOrEmpty() )
        child->SetAttribute( "Address", licence.m_url );
    // every restriction that the licence has, in words; a licence without a flag says what is allowed
    for ( CORE::CString::StringSet::const_iterator i = licence.m_restrictions.begin(); i != licence.m_restrictions.end(); ++i )
    {
        CORE::CString subject, statement;
        DescribeRestriction( *i, subject, statement );
        child->SetAttribute( subject, statement );
    }
    if ( !licence.HasRestriction( ASSETSTORE::CAssetLicence::NoMachineLearning ) )
        child->SetAttribute( "Machine learning", "allowed" );
    if ( !licence.HasRestriction( ASSETSTORE::CAssetLicence::NoCommercialUse ) )
        child->SetAttribute( "Commercial use", "allowed" );
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreInspectorData::FillPack( const ASSETSTORE::CAssetPackRecord& pack, CORE::CDataNode& node )
{GUCEF_TRACE;

    node.SetName( "Pack" );
    node.SetAttribute( "Title", pack.m_title );
    node.SetAttribute( "Seller", pack.m_seller );
    node.SetAttribute( "Source", pack.m_sourceId );
    if ( !pack.m_sourceUrl.IsNULLOrEmpty() )
        node.SetAttribute( "Address", pack.m_sourceUrl );
    if ( !pack.m_sourceVersion.IsNULLOrEmpty() )
        node.SetAttribute( "Version", pack.m_sourceVersion );
    node.SetAttribute( "State", CORE::CString( ASSETSTORE::AssetPackStateToString( pack.m_state ) ) );
    if ( !pack.m_stateReason.IsNULLOrEmpty() )
        node.SetAttribute( "Reason", pack.m_stateReason );
    node.SetAttribute( "Keeps", CORE::CString( ASSETSTORE::AssetKeepPolicyToString( pack.m_keep ) ) );
    node.SetAttribute( "Location", pack.m_locationId );
    node.SetAttribute( "Files", CORE::Int64ToString( pack.m_fileCount ) );
    node.SetAttribute( "Assets", CORE::Int64ToString( pack.m_assetCount ) );
    node.SetAttribute( "Size", CORE::Int64ToString( pack.m_sizeBytes ) + " bytes" );
    AddDescription( node, pack.m_description, pack.m_sourceUrl );
    CORE::CDataNode* classification = node.AddChild( "Classification" );
    classification->SetAttribute( "Categories", Join( pack.m_categories ) );
    classification->SetAttribute( "Kinds", Join( pack.m_kinds ) );
    classification->SetAttribute( "Themes", Join( pack.m_themes ) );
    classification->SetAttribute( "Art styles", Join( pack.m_artStyles ) );
    if ( !pack.m_unmappedCategories.empty() )
        classification->SetAttribute( "Not mapped", Join( pack.m_unmappedCategories ) );
    CORE::CDataNode* formats = node.AddChild( "Formats" );
    formats->SetAttribute( "Original", Join( pack.m_formatsOriginal ) );
    formats->SetAttribute( "Converted", pack.m_formatsConverted.empty() ? CORE::CString( "none" ) : Join( pack.m_formatsConverted ) );
    if ( pack.m_conversion.IsSet() )
    {
        CORE::CDataNode* conversion = node.AddChild( "Conversion" );
        conversion->SetAttribute( "Outcome", pack.m_conversion.outcome );
        conversion->SetAttribute( "Profile", pack.m_conversion.profile );
        if ( !pack.m_conversion.reason.IsNULLOrEmpty() )
            conversion->SetAttribute( "Reason", pack.m_conversion.reason );
        conversion->SetAttribute( "Converted", CORE::UInt32ToString( pack.m_conversion.convertedCount + pack.m_conversion.cachedCount ) );
        if ( pack.m_conversion.approximatedCount > 0 )
            conversion->SetAttribute( "Approximated", CORE::UInt32ToString( pack.m_conversion.approximatedCount ) );
        if ( pack.m_conversion.failedCount > 0 )
            conversion->SetAttribute( "Failed", CORE::UInt32ToString( pack.m_conversion.failedCount ) );
        if ( !pack.m_conversion.converters.empty() )
            conversion->SetAttribute( "Made with", Join( pack.m_conversion.converters ) );
        if ( !pack.m_conversion.reportPath.IsNULLOrEmpty() )
            conversion->SetAttribute( "Report", pack.m_conversion.reportPath );
    }
    FillLicence( pack.m_licence, node );
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreInspectorData::FillAsset( const ASSETSTORE::CAssetRecord& asset, CORE::CDataNode& node )
{GUCEF_TRACE;

    node.SetName( "Asset" );
    node.SetAttribute( "Name", asset.m_name );
    node.SetAttribute( "Kind", asset.m_kind );
    if ( !asset.m_categoryId.IsNULLOrEmpty() )
        node.SetAttribute( "Category", asset.m_categoryId );
    node.SetAttribute( "Format", asset.m_sourceFormat );
    if ( !asset.m_convertedFormat.IsNULLOrEmpty() )
        node.SetAttribute( "Converted format", asset.m_convertedFormat );
    if ( !asset.m_convertedPath.IsNULLOrEmpty() )
        node.SetAttribute( "Converted path", asset.m_convertedPath );
    node.SetAttribute( "Size", CORE::Int64ToString( asset.m_sizeBytes ) + " bytes" );
    node.SetAttribute( "Path", asset.m_originalPath );
    if ( asset.m_model.isSet )
    {
        CORE::CDataNode* model = node.AddChild( "Model" );
        AddNumber( *model, "Triangles", asset.m_model.triangles );
        AddNumber( *model, "Vertices", asset.m_model.vertices );
        AddNumber( *model, "Sub meshes", asset.m_model.subMeshes );
        AddNumber( *model, "Bones", asset.m_model.bones );
        AddNumber( *model, "Animations", asset.m_model.animations );
        AddNumber( *model, "Levels of detail", asset.m_model.lods );
        model->SetAttribute( "Rigged", asset.m_model.rigged ? "yes" : "no" );
        model->SetAttribute( "Collision", asset.m_model.hasCollision ? "yes" : "no" );
    }
    if ( asset.m_texture.isSet )
    {
        CORE::CDataNode* texture = node.AddChild( "Texture" );
        texture->SetAttribute( "Size", CORE::Int64ToString( asset.m_texture.width ) + " x " + CORE::Int64ToString( asset.m_texture.height ) );
        if ( !asset.m_texture.role.IsNULLOrEmpty() )
            texture->SetAttribute( "Role", asset.m_texture.role );
        if ( !asset.m_texture.colourSpace.IsNULLOrEmpty() )
            texture->SetAttribute( "Colour space", asset.m_texture.colourSpace );
        if ( !asset.m_texture.compression.IsNULLOrEmpty() )
            texture->SetAttribute( "Compression", asset.m_texture.compression );
    }
    if ( !asset.m_files.empty() )
    {
        CORE::CDataNode* files = node.AddChild( "Files" );
        for ( size_t i=0; i<asset.m_files.size(); ++i )
            files->SetAttribute( asset.m_files[ i ].path, CORE::Int64ToString( asset.m_files[ i ].sizeBytes ) + " bytes" );
    }
}

/*-------------------------------------------------------------------------*/

void
CAssetStoreInspectorData::FillStoreItem( const ASSETSTORE::CAssetStoreItem& item, const CORE::CString& formatId, CORE::CDataNode& node )
{GUCEF_TRACE;

    node.SetName( "Item" );
    node.SetAttribute( "Title", item.title );
    node.SetAttribute( "Seller", item.seller );
    node.SetAttribute( "Type", item.listingType );
    if ( !item.version.IsNULLOrEmpty() )
        node.SetAttribute( "Version", item.version );
    if ( !item.url.IsNULLOrEmpty() )
        node.SetAttribute( "Address", item.url );
    AddDescription( node, item.description, item.url );
    if ( !item.categories.empty() )
        node.SetAttribute( "Categories", Join( item.categories ) );
    if ( !item.tags.empty() )
        node.SetAttribute( "Tags", Join( item.tags ) );

    ASSETSTORE::CAssetLicence licence;
    licence.m_name = item.licenceName;
    licence.m_url = item.licenceUrl;
    licence.m_restrictions = item.licenceRestrictions;
    FillLicence( licence, node );

    CORE::CDataNode* formats = node.AddChild( "Formats" );
    for ( size_t f=0; f<item.formats.size(); ++f )
    {
        const ASSETSTORE::CAssetStoreFormat& format = item.formats[ f ];
        formats->SetAttribute( format.name.IsNULLOrEmpty() ? format.formatId : format.name,
                               ( format.group.IsNULLOrEmpty() ? CORE::CString::Empty : format.group + ", " ) + CORE::UInt32ToString( (UInt32) format.files.size() ) +
                               ( 1 == format.files.size() ? " file, " : " files, " ) + CORE::UInt64ToString( format.GetTotalSize() ) + " bytes" );
    }
    const ASSETSTORE::CAssetStoreFormat* chosen = formatId.IsNULLOrEmpty() ? GUCEF_NULL : item.FindFormat( formatId );
    if ( GUCEF_NULL != chosen )
    {
        CORE::CDataNode* files = node.AddChild( "Files" );
        files->SetAttribute( "Format", chosen->name.IsNULLOrEmpty() ? chosen->formatId : chosen->name );
        for ( size_t i=0; i<chosen->files.size(); ++i )
            files->SetAttribute( chosen->files[ i ].name, chosen->files[ i ].size > 0 ? CORE::UInt64ToString( chosen->files[ i ].size ) + " bytes" : CORE::CString( "size not known" ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
