/*
 *  assetpluginMAX_TestApp: a compound file writer for the synthetic 3ds Max files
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

#ifndef GUCEF_ASSETPLUGIN_MAX_TESTAPP_TESTMAXCFBWRITER_H
#define GUCEF_ASSETPLUGIN_MAX_TESTAPP_TESTMAXCFBWRITER_H

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

/**
 *  Writes compound files ([MS-CFB]) of version 3 (512 byte sectors) and version 4 (4096 byte sectors) from a tree of
 *  storages and streams. Streams below the mini stream cutoff go in the mini stream, the others in regular sectors.
 *  The sector layout can be fragmented so that the chains of the streams are not contiguous or not in
 *  increasing order, and extra FAT sectors can be added to make the DIFAT chain necessary.
 *  After Build() the layout is available so tests can damage chosen structures of the image.
 *  Entry index 0 is the root storage, the entries added after it are numbered in the order of adding.
 */
class CTestMaxCfbWriter
{
    public:

    enum EFragmentation
    {
        FRAGMENTATION_NONE = 0,         /**< the sectors of a chain follow each other */
        FRAGMENTATION_INTERLEAVED = 1,  /**< the streams take turns, one sector at a time */
        FRAGMENTATION_SHUFFLED = 2      /**< the sectors of all chains are spread over the data area in a fixed pseudo random order */
    };

    CTestMaxCfbWriter( GUCEF::UInt16 majorVersion = 3 );

    void SetMiniStreamCutoff( GUCEF::UInt32 cutoff );

    void SetFragmentation( EFragmentation fragmentation );

    /** Adds FAT sectors beyond what the sectors in use need, which have only free entries */
    void SetExtraFatSectors( GUCEF::UInt32 count );

    /** Names are UTF-8 and have to fit in 31 UTF-16 units. Returns the index of the new entry */
    GUCEF::UInt32 AddStorage( GUCEF::UInt32 parentIndex, const GUCEF::CORE::CString& name );

    GUCEF::UInt32 AddStream( GUCEF::UInt32 parentIndex, const GUCEF::CORE::CString& name, const GUCEF::CORE::CDynamicBuffer& data );

    /** Lays out and writes the image. Returns false if a name is too long or a parent is not a storage */
    bool Build( GUCEF::CORE::CDynamicBuffer& image );

    /** Writes the image to a file */
    bool BuildToFile( const GUCEF::CORE::CString& path );

    // Layout after Build()

    GUCEF::UInt32 GetSectorSize( void ) const;

    GUCEF::UInt64 GetSectorOffset( GUCEF::UInt32 sector ) const;

    /** File offset of the FAT entry of a sector */
    GUCEF::UInt64 GetFatEntryOffset( GUCEF::UInt32 sector ) const;

    /** File offset of the mini FAT entry of a mini sector */
    GUCEF::UInt64 GetMiniFatEntryOffset( GUCEF::UInt32 miniSector ) const;

    /** File offset of the directory entry of an entry */
    GUCEF::UInt64 GetDirEntryOffset( GUCEF::UInt32 entryIndex ) const;

    /** Sectors of a stream, mini sectors if it lives in the mini stream. For the root: the sectors of the mini stream */
    const GUCEF::vector< GUCEF::UInt32 >& GetChain( GUCEF::UInt32 entryIndex ) const;

    bool IsInMiniStream( GUCEF::UInt32 entryIndex ) const;

    const GUCEF::vector< GUCEF::UInt32 >& GetFatSectors( void ) const;

    const GUCEF::vector< GUCEF::UInt32 >& GetDifatSectors( void ) const;

    const GUCEF::vector< GUCEF::UInt32 >& GetDirectorySectors( void ) const;

    private:

    /** A directory entry under construction: a plain value holder of the writer, the members are public on purpose */
    class SNode
    {
        public:

        GUCEF::CORE::CString name;
        bool isStorage;
        GUCEF::UInt32 parent;
        GUCEF::CORE::CDynamicBuffer data;
        GUCEF::vector< GUCEF::UInt32 > children;
        GUCEF::UInt32 left;
        GUCEF::UInt32 right;
        GUCEF::UInt32 child;
        GUCEF::UInt8 color;
        bool isMini;
        GUCEF::vector< GUCEF::UInt32 > chain;
        SNode( void ) : isStorage( false ), parent( 0 ), left( 0xFFFFFFFF ), right( 0xFFFFFFFF ), child( 0xFFFFFFFF ), color( 1 ), isMini( false ) {}
    };

    static bool NameToUtf16( const GUCEF::CORE::CString& name, GUCEF::vector< GUCEF::UInt16 >& units );

    static int CompareNames( const GUCEF::vector< GUCEF::UInt16 >& a, const GUCEF::vector< GUCEF::UInt16 >& b );

    GUCEF::UInt32 BuildSiblingTree( const GUCEF::vector< GUCEF::UInt32 >& sorted, GUCEF::Int32 low, GUCEF::Int32 high, GUCEF::UInt32 depth, GUCEF::UInt32& maxDepth, GUCEF::vector< GUCEF::UInt32 >& depths );

    void AssignSectors( const GUCEF::vector< GUCEF::UInt32 >& streamNodes, bool mini, GUCEF::UInt32 firstSector );

    private:

    GUCEF::UInt16 m_majorVersion;
    GUCEF::UInt32 m_cutoff;
    EFragmentation m_fragmentation;
    GUCEF::UInt32 m_extraFatSectors;
    GUCEF::vector< SNode > m_nodes;

    GUCEF::UInt32 m_sectorSize;
    GUCEF::vector< GUCEF::UInt32 > m_dirSectors;
    GUCEF::vector< GUCEF::UInt32 > m_miniFatSectors;
    GUCEF::vector< GUCEF::UInt32 > m_fatSectors;
    GUCEF::vector< GUCEF::UInt32 > m_difatSectors;
};

#endif /* GUCEF_ASSETPLUGIN_MAX_TESTAPP_TESTMAXCFBWRITER_H ? */
