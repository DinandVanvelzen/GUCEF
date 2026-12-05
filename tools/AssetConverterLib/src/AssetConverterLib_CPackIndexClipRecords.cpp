/*
 *  AssetConverterLib: the records of the pack index for the animation clips of a conversion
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

#include <math.h>

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#include "AssetConverterLib_CAssetAnimationExporter.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CPACKGROUPVOCABULARY_H
#include "AssetConverterLib_CPackGroupVocabulary.h"
#define ASSETCONVERTERLIB_CPACKGROUPVOCABULARY_H
#endif /* ASSETCONVERTERLIB_CPACKGROUPVOCABULARY_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#include "AssetConverterLib_CPackIndexClipRecords.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CPackIndexClipRecords::Kind = "animation-clip";
const CORE::CString CPackIndexClipRecords::SourceRelation = "dependsOn";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
TextOf( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

/** A time or rate to a thousandth, so the record reads back as it was written */
CORE::CVariant
Rounded( const CORE::CDataNode& node, const char* name )
{
    const Float64 value = node.GetAttributeValueOrChildValueByName( name ).AsFloat64( 0.0, true );
    return CORE::CVariant( (Float64) ( floor( value * 1000.0 + 0.5 ) / 1000.0 ) );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CPackIndexClipRecords::IsClip( const CPackIndexResource& resource )
{GUCEF_TRACE;

    return Kind == resource.kind;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPackIndexClipRecords::GetSourcePath( const CPackIndexResource& resource )
{GUCEF_TRACE;

    if ( IsClip( resource ) )
        for ( size_t r=0; r<resource.refs.size(); ++r )
            if ( SourceRelation == resource.refs[ r ].kind )
                return resource.refs[ r ].path;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CPackIndexClipRecords::FromSidecar( const CORE::CDataNode& sidecar                  ,
                                    const CPackIndexResource& source                ,
                                    const CORE::CString& intermediateDir            ,
                                    const CORE::CString& idBase                     ,
                                    CPackIndexResource::TResourceVector& records    )
{GUCEF_TRACE;

    const CORE::CDataNode* rig = sidecar.FindChild( "rig" );
    const CORE::CDataNode* animation = GUCEF_NULL != rig ? rig->FindChild( CAssetAnimationExporter::FactsName ) : GUCEF_NULL;
    const CORE::CDataNode* clips = GUCEF_NULL != animation ? animation->FindChild( "clips" ) : GUCEF_NULL;
    if ( GUCEF_NULL == clips )
        return;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( CORE::CDataNode::const_iterator c = clips->ConstBegin(); c != clips->ConstEnd(); ++c )
    {
        const CORE::CDataNode& clip = *(*c);
        const CORE::CString file = TextOf( clip, "file" );
        const CORE::CString vfsPath = CVfsPaths::Join( intermediateDir, file );
        if ( file.IsNULLOrEmpty() || !vfs.FileExists( vfsPath ) )
            continue;

        CPackIndexResource record;
        record.path = file;
        record.id = CPackIndexResource::MakeId( idBase, file );
        record.name = CVfsPaths::NameOf( file );
        record.title = TextOf( clip, "name" );
        record.kind = Kind;
        record.storeKind = Kind;
        record.group = CPackGroupVocabulary::Animations;
        const CORE::CString space = TextOf( clip, "space" );
        const CORE::CString profile = TextOf( clip, "profile" );
        record.subGroup = profile.IsNULLOrEmpty() ? CORE::CString( "skeleton-clips" ) : profile;
        record.groupRule = "clip";
        record.format = CVfsPaths::ExtensionOf( file );
        record.size = vfs.GetFileSize( vfsPath );
        record.stats[ "lengthS" ] = Rounded( clip, "lengthS" );
        record.stats[ "frameRate" ] = Rounded( clip, "frameRate" );
        record.SetStat( "tracks", clip.GetAttributeValueOrChildValueByName( "tracks" ).AsUInt64( 0, true ) );
        record.stats[ "skeleton" ] = CORE::CVariant( TextOf( clip, "skeleton" ) );
        const CORE::CString decode = TextOf( clip, "decode" );
        if ( !decode.IsNULLOrEmpty() )
            record.stats[ "muscleDecode" ] = CORE::CVariant( decode );
        record.stats[ "clipSpace" ] = CORE::CVariant( space );
        if ( !profile.IsNULLOrEmpty() )
            record.stats[ "rigProfile" ] = CORE::CVariant( profile );
        record.stats[ "loop" ] = CORE::CVariant( clip.GetAttributeValueOrChildValueByName( "loop" ).AsBool( false, true ) );
        record.stats[ "rootMotion" ] = CORE::CVariant( TextOf( clip, "rootMotion" ) );
        record.stats[ "additive" ] = CORE::CVariant( TextOf( clip, "additive" ) );
        record.stats[ "sourceAssetId" ] = CORE::CVariant( source.id );
        clip.GetValuesOfChildByName( "tags", record.tags );

        CPackIndexReference ref;
        ref.kind = SourceRelation;
        ref.to = source.id;
        ref.path = source.path;
        ref.optional = true;
        record.refs.push_back( ref );

        record.outputs.cacheKey = source.outputs.cacheKey;
        record.outputs.intermediate.path = file;
        record.outputs.intermediate.size = record.size;
        record.outputs.intermediate.sha256 = CContentHash::HashFile( vfsPath );
        record.outputs.sidecar = source.outputs.sidecar;
        record.held = source.held;
        record.licenceRef = source.licenceRef;
        record.status.state = CPackIndexStatus::Converted;
        CPackIndexStepStatus import( CPackIndexStepStatus::Fresh );
        import.key = source.outputs.cacheKey;
        record.status.SetStep( CPackIndexStatus::StepImport, import );
        records.push_back( record );
    }
}

/*-------------------------------------------------------------------------*/

void
CPackIndexClipRecords::Replace( CPackIndexDocument& document                           ,
                                const CORE::CString::StringSet& sources                ,
                                const CPackIndexResource::TResourceVector& records     )
{GUCEF_TRACE;

    // the analysis of a record that stays is kept
    typedef GUCEF::map< CORE::CString, CPackIndexResource > TRecordMap;
    TRecordMap old;
    CPackIndexResource::TResourceVector kept;
    kept.reserve( document.resources.size() + records.size() );
    for ( size_t i=0; i<document.resources.size(); ++i )
    {
        const CPackIndexResource& resource = document.resources[ i ];
        if ( IsClip( resource ) && sources.end() != sources.find( GetSourcePath( resource ) ) )
            old[ resource.path ] = resource;
        else
            kept.push_back( resource );
    }
    for ( size_t i=0; i<records.size(); ++i )
    {
        CPackIndexResource record = records[ i ];
        TRecordMap::const_iterator previous = old.find( record.path );
        if ( previous != old.end() && (*previous).second.outputs.intermediate.sha256 == record.outputs.intermediate.sha256 )
        {
            const CPackIndexStepStatus* analyse = (*previous).second.status.FindStep( CPackIndexStatus::StepAnalyse );
            if ( GUCEF_NULL != analyse )
                record.status.SetStep( CPackIndexStatus::StepAnalyse, *analyse );
            record.thumbnails = (*previous).second.thumbnails;
            record.digest = (*previous).second.digest;
        }
        kept.push_back( record );
    }
    document.resources.swap( kept );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
