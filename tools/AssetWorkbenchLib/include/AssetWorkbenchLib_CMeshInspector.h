/*
 *  AssetWorkbenchLib: the statistics of a mesh as the inspector shows them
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

#ifndef ASSETWORKBENCHLIB_CMESHINSPECTOR_H
#define ASSETWORKBENCHLIB_CMESHINSPECTOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#include "AssetWorkbenchLib_SMeshStatistics.h"
#define ASSETWORKBENCHLIB_SMESHSTATISTICS_H
#endif /* ASSETWORKBENCHLIB_SMESHSTATISTICS_H ? */

#ifndef ASSETWORKBENCHLIB_MACROS_H
#include "AssetWorkbenchLib_macros.h"
#define ASSETWORKBENCHLIB_MACROS_H
#endif /* ASSETWORKBENCHLIB_MACROS_H ? */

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
 *  What the inspector of a model lists of the facts of its mesh, whatever engine holds the mesh: the statistics as a data tree and the
 *  size of memory as a short text. The facts themselves are read by the inspector of the engine (COgreMeshInspector).
 */
class ASSETWORKBENCHLIB_PUBLIC_CPP CMeshInspector
{
    public:

    /** The statistics as the data tree the inspector shows, in the groups Statistics and Features */
    static void WriteToDataNode( const SMeshStatistics& statistics, CORE::CDataNode& node );

    /** The size of bytes as a short text, "1.5 MB" */
    static CORE::CString FormatByteCount( UInt64 bytes );

    private:

    CMeshInspector( void );
    CMeshInspector( const CMeshInspector& src );
    CMeshInspector& operator=( const CMeshInspector& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETWORKBENCHLIB_CMESHINSPECTOR_H ? */
