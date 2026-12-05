/*
 *  AssetWorkbenchLib: the document that tells what a capture run wrote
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

#ifndef ASSETWORKBENCHLIB_CCAPTURERESULTDOCUMENT_H
#define ASSETWORKBENCHLIB_CCAPTURERESULTDOCUMENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETCAPTURE_H
#include "AssetWorkbenchLib_CAssetCapture.h"
#define ASSETWORKBENCHLIB_CASSETCAPTURE_H
#endif /* ASSETWORKBENCHLIB_CASSETCAPTURE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  What a capture run of the command line tells the program that started it (--capture-result), as JSON:
 *
 *      { "format": "gucef.capture-result", "version": 1, "stage": "cooked", "tile": 256, "sheetSize": 524,
 *        "complete": true,
 *        "entries": [ { "path": "<VFS path asked for>", "ok": true, "file": "<name of the sheet in the capture folder>",
 *                       "kind": "scene", "views": [ "front", "side", "top", "threeQuarter" ],
 *                       "bounds": { "min": [ x, y, z ], "max": [ x, y, z ] }, "statistics": { ... } },
 *                     { "path": "...", "ok": false, "reason": "..." } ] }
 *
 *  The stage is a label of the caller. The document is written again after every asset ("complete": false until the
 *  last one), so what was done is known also when the run ends before it is through. The file is replaced atomically.
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CCaptureResultDocument
{
    public:

    static const CORE::CString FormatName;      /**< "gucef.capture-result" */
    static const UInt32 FormatVersion = 1;

    CCaptureResultDocument( void );
    ~CCaptureResultDocument();

    /** Starts an empty document for a run; 'stage' may be empty */
    void Start( const CORE::CString& stage, UInt32 tileSize );

    /** A sheet that was written as the file 'fileName' of the capture folder. 'fourViewLayout': the layout of the four view preset */
    void AddSheet( const CORE::CString& vfsPath, const CORE::CString& fileName, const CAssetCapture::SSheetInfo& info, bool fourViewLayout );

    /** An asset that gave no sheet */
    void AddFailure( const CORE::CString& vfsPath, const CORE::CString& reason );

    void SetComplete( void );

    const CORE::CDataNode& GetTree( void ) const;

    /** Writes the document to a file of the disk */
    bool Save( const CORE::CString& path, CORE::CString& problem ) const;

    private:

    CORE::CDataNode* AddEntry( const CORE::CString& vfsPath, bool ok );

    CORE::CDataNode m_tree;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CCAPTURERESULTDOCUMENT_H ? */
