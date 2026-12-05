/*
 *  gucefGUPPACK: GUCEF library for the guppack asset package format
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


#ifndef GUCEF_GUPPACK_CGUPPACKBUILDERSETTINGS_H
#define GUCEF_GUPPACK_CGUPPACKBUILDERSETTINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKFORMAT_H
#include "gucefGUPPACK_CGupPackFormat.h"
#define GUCEF_GUPPACK_CGUPPACKFORMAT_H
#endif /* GUCEF_GUPPACK_CGUPPACKFORMAT_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKVOLUMESINK_H
#include "gucefGUPPACK_IGupPackVolumeSink.h"
#define GUCEF_GUPPACK_IGUPPACKVOLUMESINK_H
#endif /* GUCEF_GUPPACK_IGUPPACKVOLUMESINK_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKBLOCKOBSERVER_H
#include "gucefGUPPACK_IGupPackBlockObserver.h"
#define GUCEF_GUPPACK_IGUPPACKBLOCKOBSERVER_H
#endif /* GUCEF_GUPPACK_IGUPPACKBLOCKOBSERVER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKSECURITYSETTINGS_H
#include "gucefGUPPACK_CGupPackSecuritySettings.h"
#define GUCEF_GUPPACK_CGUPPACKSECURITYSETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKSECURITYSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUPPACK {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EGupPackChunkingMode
{
    GUPPACK_CHUNKING_FIXED = 0,             /**< every block has the nominal size, the last of an entry is shorter */
    GUPPACK_CHUNKING_CONTENT_DEFINED        /**< the block boundaries follow the content (FastCDC), so an insertion shifts only the blocks near it */
};

/**
 *  The settings of a pack: layout, identity, block size and chunking, solid blocks, overlay binding and security.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackBuilderSettings
{
    public:

    CGupPackBuilderSettings( void );
    CGupPackBuilderSettings( const CGupPackBuilderSettings& src );
    CGupPackBuilderSettings& operator=( const CGupPackBuilderSettings& src );
    ~CGupPackBuilderSettings();

    /** not owned; when given the pack is built in the split layout: the output holds the index and the volumes the blocks */
    IGupPackVolumeSink* GetVolumeSink( void ) const;
    void SetVolumeSink( IGupPackVolumeSink* value );

    /** the size at which a new volume is started, 0 = one volume. A passthrough entry is never split over volumes */
    UInt64 GetMaxVolumeSize( void ) const;
    void SetMaxVolumeSize( UInt64 value );

    /** compress, seal and hash the blocks on the workers (the output is the same either way) */
    bool GetUseWorkers( void ) const;
    void SetUseWorkers( bool value );

    /** a patch pack: it holds the entries that are new or changed and binds the exact base. Needs a signature */
    bool GetOverlay( void ) const;
    void SetOverlay( bool value );

    /** of the base that a patch pack binds */
    const UInt8* GetBasePackId( void ) const;
    void SetBasePackId( const UInt8* value16 );

    /** the root digest of that base, as GetRootDigest() of the builder of the base or of the loaded index gives it */
    const UInt8* GetBaseRootDigest( void ) const;
    void SetBaseRootDigest( const UInt8* value32 );

    const CORE::CString& GetPackName( void ) const;
    void SetPackName( const CORE::CString& value );

    /** 16 bytes */
    const UInt8* GetPackId( void ) const;
    void SetPackId( const UInt8* value16 );

    /** 16 bytes */
    const UInt8* GetTitleId( void ) const;
    void SetTitleId( const UInt8* value16 );

    UInt64 GetGeneration( void ) const;
    void SetGeneration( UInt64 value );

    /** 14 to 20, default 16 (64 KiB); with content defined chunking the nominal (average) size */
    UInt32 GetBlockSizeLog2( void ) const;
    void SetBlockSizeLog2( UInt32 value );

    /** 9 to 21, default 12 (4 KiB) */
    UInt32 GetAlignmentLog2( void ) const;
    void SetAlignmentLog2( UInt32 value );

    /** default 16 */
    UInt32 GetViewGranularityLog2( void ) const;
    void SetViewGranularityLog2( UInt32 value );

    /** pack small entries into shared blocks */
    bool GetUseSolidBlocks( void ) const;
    void SetUseSolidBlocks( bool value );

    /** entries up to this size are packed into solid blocks, 0 = a quarter of the block size */
    UInt32 GetSolidMaxEntrySize( void ) const;
    void SetSolidMaxEntrySize( UInt32 value );

    /** how the content of an entry is cut into blocks */
    EGupPackChunkingMode GetChunkingMode( void ) const;
    void SetChunkingMode( EGupPackChunkingMode value );

    /** content defined chunking: the smallest block, 0 = a quarter of the average (the nominal block size) */
    UInt32 GetCdcMinSize( void ) const;
    void SetCdcMinSize( UInt32 value );

    /** content defined chunking: the largest block, 0 = four times the average, at most 4 MiB */
    UInt32 GetCdcMaxSize( void ) const;
    void SetCdcMaxSize( UInt32 value );

    const CORE::CString& GetCreatorTool( void ) const;
    void SetCreatorTool( const CORE::CString& value );

    /** not owned; sees every block of the pack before it is written, see IGupPackBlockObserver */
    IGupPackBlockObserver* GetBlockObserver( void ) const;
    void SetBlockObserver( IGupPackBlockObserver* value );

    /** signing, encryption and hidden names */
    const CGupPackSecuritySettings& GetSecurity( void ) const;
    CGupPackSecuritySettings& GetSecurity( void );
    void SetSecurity( const CGupPackSecuritySettings& value );

    private:

    IGupPackVolumeSink* m_volumeSink;
    UInt64 m_maxVolumeSize;
    bool m_useWorkers;
    bool m_overlay;
    UInt8 m_basePackId[ 16 ];
    UInt8 m_baseRootDigest[ 32 ];
    CORE::CString m_packName;
    UInt8 m_packId[ 16 ];
    UInt8 m_titleId[ 16 ];
    UInt64 m_generation;
    UInt32 m_blockSizeLog2;
    UInt32 m_alignmentLog2;
    UInt32 m_viewGranularityLog2;
    bool m_useSolidBlocks;
    UInt32 m_solidMaxEntrySize;
    EGupPackChunkingMode m_chunkingMode;
    UInt32 m_cdcMinSize;
    UInt32 m_cdcMaxSize;
    CORE::CString m_creatorTool;
    IGupPackBlockObserver* m_blockObserver;
    CGupPackSecuritySettings m_security;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKBUILDERSETTINGS_H ? */
