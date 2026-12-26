/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_ASSETSTORE_CASSETFILERESULTCOLLECTOR_H
#define GUCEF_ASSETSTORE_CASSETFILERESULTCOLLECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETSTORE_CIASSETFILEVISITOR_H
#include "gucefASSETSTORE_CIAssetFileVisitor.h"
#define GUCEF_ASSETSTORE_CIASSETFILEVISITOR_H
#endif /* GUCEF_ASSETSTORE_CIASSETFILEVISITOR_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Makes the results of a search for files from the rows of a scan: counts each file once, however many assets have it,
 *  and keeps the first files in the order of the search up to the end of the page asked for, so the memory in use grows
 *  with the page and not with the result. A file that several assets have is kept under the asset with the highest score
 *  and, among equal scores, the lowest id. Besides the kept files it holds 16 bytes per row for the count; past the
 *  bound of rows the count stops and the total is a lower bound.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetFileResultCollector : public CIAssetFileVisitor
{
    public:

    enum ESortOrder
    {
        SORT_RELEVANCE = 0,     /**< score, then name, path, pack */
        SORT_NAME         ,     /**< name, then path, pack */
        SORT_PATH         ,     /**< path, then pack */
        SORT_SIZE               /**< largest first, then name, path, pack */
    };

    /** The order of the files: a rank (the lower the earlier), then a text, the path and the pack, which make it total */
    class CSortKey
    {
        public:

        Int64 rank;
        CORE::CString text;
        CORE::CString path;
        CORE::CString packId;

        CSortKey( void ) : rank( 0 ), text(), path(), packId() {}
        bool operator<( const CSortKey& other ) const;
    };

    /** A kept file */
    class CFile
    {
        public:

        UInt32 asset;                /**< the number of the asset, in the order of AddAsset() */
        Int64 sizeBytes;
        CORE::CString digest;
        CORE::CString role;

        CFile( void ) : asset( 0 ), sizeBytes( 0 ), digest(), role() {}
    };

    typedef GUCEF::map< CSortKey, CFile > TFileMap;
    typedef GUCEF::vector< UInt32 > TAssetNumberVector;

    CAssetFileResultCollector( ESortOrder sortOrder, UInt64 keepCount, UInt64 maxCountedRows );
    virtual ~CAssetFileResultCollector() GUCEF_VIRTUAL_OVERRIDE;

    /** Names an asset whose files are taken, with its score. In increasing order of the ids; the files of other assets are dropped */
    void AddAsset( const CORE::CString& assetId, Int64 score );

    virtual void OnAssetFile( const CAssetFileRow& file ) GUCEF_VIRTUAL_OVERRIDE;

    /** The kept files in order */
    const TFileMap& GetFiles( void ) const;

    /** The score of an asset by its number */
    Int64 GetScore( UInt32 asset ) const;

    /**
     *  The number of distinct files seen, and for each the asset with the lowest number that has it: what the facets
     *  count. isLowerBound is set when not every file was counted
     */
    UInt64 CountFiles( TAssetNumberVector& assetOfEachFile, bool& isLowerBound );

    private:

    /** Drops the rows of a file counted already; the rows left hold the lowest asset of each file */
    void Compact( void );

    CAssetFileResultCollector( const CAssetFileResultCollector& src );              /**< not implemented */
    CAssetFileResultCollector& operator=( const CAssetFileResultCollector& src );   /**< not implemented */

    private:

    typedef GUCEF::map< CORE::CString, UInt32 > TAssetNumberMap;
    typedef GUCEF::map< CORE::CString, CSortKey > TKeptMap;
    typedef GUCEF::vector< std::pair< UInt64, UInt32 > > TCountedVector;

    ESortOrder m_sortOrder;
    UInt64 m_keepCount;
    UInt64 m_maxCountedRows;
    bool m_countIsLowerBound;
    TAssetNumberMap m_assetNumbers;
    GUCEF::vector< Int64 > m_scores;
    TFileMap m_files;
    TKeptMap m_kept;                 /**< the key of each kept file by its pack and path */
    TCountedVector m_counted;        /**< the hash of pack and path, and the asset number */
    CSortKey m_key;                  /**< scratch, reused per row */
    CORE::CString m_fileId;          /**< scratch, reused per row */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETFILERESULTCOLLECTOR_H ? */
