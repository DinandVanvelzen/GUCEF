/*
 *  assetpluginUNREAL: The SoundWave export: the properties and the imported audio file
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

#include "assetpluginUNREAL_CUnrealPropertyReader.h"
#include "assetpluginUNREAL_CUnrealObjectProperties.h"
#include "assetpluginUNREAL_CUnrealEditorBulkData.h"
#include "assetpluginUNREAL_CUnrealLegacyBulkData.h"
#include "assetpluginUNREAL_CUnrealLegacyPayloadReader.h"
#include "assetpluginUNREAL_CUnrealCompressedBuffer.h"

#include "assetpluginUNREAL_CUnrealSoundWaveReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Bytes an FName takes in an export: the index into the name table and the number */
const UInt64 NameSize = 8;

/**
 *  The flags legacy bulk data may have, up to BULKDATA_WorkspaceDomainPayload (1 << 17) and BULKDATA_LazyLoadable (1 << 18),
 *  which UE 4.27 sets on the RawData of some imported sounds; a header with others is not one
 */
const UInt32 KnownLegacyFlags = 0x7FFFF;

/** A legacy bulk data header that makes sense in a package of 'packageSize' bytes */
bool
IsPlausible( const CUnrealLegacyBulkData& bulk, UInt64 packageSize )
{
    return 0 == ( bulk.flags & ~KnownLegacyFlags ) && bulk.sizeOnDisk >= 0 && bulk.elementCount >= 0 &&
           (UInt64) bulk.sizeOnDisk <= packageSize && bulk.offsetInFile >= 0;
}

/** An editor bulk data record that makes sense */
bool
IsPlausible( const CUnrealEditorBulkData& bulk )
{
    return 0 == ( bulk.flags & ~0xFFFFu );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUnrealSoundWaveReader::SSoundSource::SSoundSource( void )
    : name()
    , looping( false )
    , volume( 1.0f )
    , pitch( 1.0f )
    , channels( 0 )
    , sampleRate( 0 )
    , duration( 0.0f )
    , attenuation()
    , hasPayload( false )
    , isLegacyPayload( false )
    , payload()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUnrealSoundWaveReader::CUnrealSoundWaveReader( void )
    : m_error()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CUnrealSoundWaveReader::GetError( void ) const
{GUCEF_TRACE;

    return m_error;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSoundWaveReader::Read( CUnrealPackage& package, UInt32 exportIndex, SSoundSource& out )
{GUCEF_TRACE;

    out = SSoundSource();
    m_error.Clear();
    if ( exportIndex >= package.GetExports().size() )
    {
        m_error = "The export does not exist";
        return false;
    }
    out.name = package.GetExports()[ exportIndex ].objectName;

    CUnrealArchiveReader reader;
    if ( !package.OpenExportRange( exportIndex, reader ) )
    {
        m_error = "The data of the sound export cannot be opened";
        return false;
    }
    CORE::CDataNode root( "root" );
    CUnrealPropertyReader properties( package );
    if ( !properties.ReadExport( reader, root, "SoundWave" ) )
    {
        m_error = "The properties of the sound cannot be read: " + reader.GetError();
        return false;
    }
    const CUnrealObjectProperties values( root );
    out.looping = values.GetBool( "bLooping", false );
    out.volume = (Float32) values.GetDouble( "Volume", 1.0 );
    out.pitch = (Float32) values.GetDouble( "Pitch", 1.0 );
    out.channels = (UInt32) values.GetInt32( "NumChannels", 0 );
    out.sampleRate = (UInt32) values.GetInt32( "SampleRate", values.GetInt32( "ImportedSampleRate", 0 ) );
    out.duration = (Float32) values.GetDouble( "Duration", 0.0 );
    const CORE::CDataNode* attenuation = values.Find( "AttenuationSettings" );
    if ( GUCEF_NULL != attenuation )
        out.attenuation = attenuation->GetAttributeValue( "path" ).AsString();

    // the native data: the object guid (a flag, the guid when set), bCooked, then (on older engines) the name of the
    // compression, then RawData
    if ( reader.ReadBool32() )
    {
        CUnrealGuid objectGuid;
        reader.ReadGuid( objectGuid );
    }
    if ( reader.ReadBool32() )
    {
        m_error = "The sound is cooked: the package holds the compressed forms of the platforms, not the imported file";
        return false;
    }
    if ( reader.HasError() )
    {
        m_error = "The native data of the sound cannot be read: " + reader.GetError();
        return false;
    }
    return ReadRawData( reader, package, out );
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSoundWaveReader::ReadRawData( CUnrealArchiveReader& reader, CUnrealPackage& package, SSoundSource& out )
{GUCEF_TRACE;

    const CUnrealVersionContext& versions = package.GetVersions();
    const UInt64 packageSize = package.GetSource().GetSize();
    const UInt64 start = reader.GetPosition();

    // the bulk data right after bCooked, else after a 4 byte field or the name of the compression the older engines write
    // there: the first position whose header makes sense and whose payload is in the package. A UE5 package holds
    // editor bulk data, or the legacy bulk data of the engines before it (the early UE5 versions kept that for sounds)
    static const UInt64 shifts[] = { 0, 4, NameSize };
    const bool editorFirst = versions.IsAtLeast( UE5_PAYLOAD_TOC );
    bool havePlausible = false;
    SSoundSource plausible;
    for ( UInt32 attempt=0; attempt<( editorFirst ? 6u : 3u ); ++attempt )
    {
        reader.ClearError();
        if ( !reader.Seek( start + shifts[ attempt % 3 ] ) )
            continue;
        SSoundSource candidate = out;
        if ( editorFirst && attempt < 3 )
        {
            CUnrealEditorBulkData bulk;
            if ( !bulk.Read( reader, versions ) || !IsPlausible( bulk ) )
                continue;
            bulk.ToReference( package.HasTrailer() ? &package.GetTrailer() : GUCEF_NULL, packageSize, candidate.payload );
            candidate.isLegacyPayload = false;
        }
        else
        {
            CUnrealLegacyBulkData bulk;
            if ( !bulk.Read( reader, versions ) || !IsPlausible( bulk, packageSize ) )
                continue;
            bulk.ToReference( package.GetSummary().bulkDataStartOffset, reader.GetPosition(), packageSize, candidate.payload );
            candidate.isLegacyPayload = true;
        }
        candidate.hasPayload = CUnrealPayloadReference::KIND_NONE != candidate.payload.kind;
        if ( CUnrealPayloadReference::KIND_UNAVAILABLE != candidate.payload.kind && CUnrealPayloadReference::KIND_EMPTY != candidate.payload.kind )
        {
            out = candidate;
            return true;
        }
        if ( !havePlausible || ( CUnrealPayloadReference::KIND_EMPTY == candidate.payload.kind && CUnrealPayloadReference::KIND_EMPTY != plausible.payload.kind ) )
        {
            havePlausible = true;
            plausible = candidate;
        }
    }
    if ( havePlausible )
    {
        // no position gives a payload that is in the package: an empty one, else the first header that made sense says why
        out = plausible;
        return true;
    }
    m_error = "The bulk data of the imported sound file (RawData) cannot be read at " + CORE::UInt64ToString( start ) + " to " +
              CORE::UInt64ToString( start + NameSize ) + " in the export: " + reader.GetError();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUnrealSoundWaveReader::ReadAudioFile( CUnrealPackage& package, CIUnrealOodleProvider* provider, const SSoundSource& source,
                                       CORE::CDynamicBuffer& file, bool& providerMissing )
{GUCEF_TRACE;

    m_error.Clear();
    providerMissing = false;
    file.Clear();
    if ( !source.hasPayload || CUnrealPayloadReference::KIND_EMPTY == source.payload.kind )
    {
        m_error = "The sound holds no imported file";
        return false;
    }
    if ( !source.payload.IsReadable() )
    {
        m_error = "The imported sound file is not in this package: " + source.payload.reason;
        return false;
    }
    if ( source.isLegacyPayload )
    {
        bool codecMissing = false;
        if ( !CUnrealLegacyPayloadReader::Read( package, source.payload, file, codecMissing, m_error ) )
        {
            providerMissing = codecMissing;
            return false;
        }
        return true;
    }
    CUnrealCompressedBuffer buffer( package, provider );
    if ( !buffer.Open( source.payload ) || !buffer.ReadAll( file ) )
    {
        m_error = buffer.GetError();
        providerMissing = buffer.IsProviderMissing();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
