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

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H
#define GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CIOACCESS_H
#include "CIOAccess.h"
#define GUCEF_CORE_CIOACCESS_H
#endif /* GUCEF_CORE_CIOACCESS_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#include "gucefGUPPACK_IGupPackRootSource.h"
#define GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H
#endif /* GUCEF_GUPPACK_IGUPPACKROOTSOURCE_H ? */

#ifndef GUCEF_GUPPACK_IGUPPACKVOLUMESINK_H
#include "gucefGUPPACK_IGupPackVolumeSink.h"
#define GUCEF_GUPPACK_IGUPPACKVOLUMESINK_H
#endif /* GUCEF_GUPPACK_IGUPPACKVOLUMESINK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTASETTINGS_H
#include "gucefGUPPACK_CGupPackDeltaSettings.h"
#define GUCEF_GUPPACK_CGUPPACKDELTASETTINGS_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTASETTINGS_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTASTATISTICS_H
#include "gucefGUPPACK_CGupPackDeltaStatistics.h"
#define GUCEF_GUPPACK_CGUPPACKDELTASTATISTICS_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTASTATISTICS_H ? */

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

/**
 *  Generates a delta pack (`.guppackdelta`) from two roots: a base and a result, each a directory, a set of files or
 *  a pack, read through IGupPackRootSource.
 *
 *  The comparison finds the files and the directories that are new, deleted and changed. For a changed or new file the
 *  delta holds the block level difference: the result content as a list of blocks, of which the blocks that the base
 *  has are references and the others are carried, as they would be stored in a pack (compressed with the codec of the
 *  entry, sealed when the pack is encrypted). Two packs are compared by their block tables, so an unchanged file is
 *  not read. A root that is not a pack has its content cut into blocks by a builder with the chunking of the base, so
 *  that content which did not change gives the blocks that the base pack has.
 *
 *  Block boundaries: with fixed blocks a change that moves the content of a file shifts every later block, which then
 *  all differ; with content defined chunking (a base pack built with it) only the blocks near the change differ. The
 *  statistics say how many blocks travel and how many are reused.
 *
 *  Reading and sealing of the content run on the workers of the library. The generator makes one delta at a time.
 */
class GUCEF_GUPPACK_EXPORT_CPP CGupPackDeltaGenerator
{
    public:

    CGupPackDeltaGenerator( void );
    ~CGupPackDeltaGenerator();

    /** writes the delta pack to the output, which has to be empty and to support writing and seeking */
    bool Generate( IGupPackRootSource& base                      ,
                   IGupPackRootSource& result                    ,
                   const CGupPackDeltaSettings& settings         ,
                   CORE::CIOAccess& output                       ,
                   CGupPackDeltaStatistics& statistics           );

    /** writes the delta pack to the volume with index 0 that the sink creates: a delta pack is one file */
    bool Generate( IGupPackRootSource& base                      ,
                   IGupPackRootSource& result                    ,
                   const CGupPackDeltaSettings& settings         ,
                   IGupPackVolumeSink& sink                      ,
                   CGupPackDeltaStatistics& statistics           );

    /** why the last generation failed */
    const CORE::CString& GetErrorMessage( void ) const;

    private:

    CGupPackDeltaGenerator( const CGupPackDeltaGenerator& src );
    CGupPackDeltaGenerator& operator=( const CGupPackDeltaGenerator& src );

    bool Fail( const CORE::CString& message );

    private:

    CORE::CString m_error;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUPPACK */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUPPACK_CGUPPACKDELTAGENERATOR_H ? */
