/*
 *  ProjectGen: Library to generate module/project files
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

#ifndef GUCEF_PROJECTGEN_CSCRATCHGENERATION_H
#define GUCEF_PROJECTGEN_CSCRATCHGENERATION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_PROJECTGEN_CINCREMENTALPROJECTINFO_H
#include "gucefProjectGen_CIncrementalProjectInfo.h"
#define GUCEF_PROJECTGEN_CINCREMENTALPROJECTINFO_H
#endif /* GUCEF_PROJECTGEN_CINCREMENTALPROJECTINFO_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A file the generators produce that is not in the tree as they produce it */
class GUCEF_PROJECTGEN_PUBLIC_CPP CGeneratedFileDifference
{
    public:

    enum EKind
    {
        KIND_MISSING    ,       /**< the file is not in the tree */
        KIND_DIFFERS            /**< the file is in the tree with other content */
    };

    EKind kind;
    CORE::CString treePath;         /**< where the file is, or would be, in the tree */
    CORE::CString scratchPath;      /**< where the generated file is */
    CORE::CString moduleDir;        /**< the module dir the file is in; empty for files outside the module dirs, such as the files of the targets */
    UInt32 firstDifferingLine;      /**< 1 based, 0 for a missing file */
    CORE::CString treeLine;         /**< that line in the tree, shortened */
    CORE::CString generatedLine;    /**< that line as generated, shortened */

    CGeneratedFileDifference( void );
};

/*-------------------------------------------------------------------------*/

class GUCEF_PROJECTGEN_PUBLIC_CPP CScratchGenerationResult
{
    public:

    bool generated;                                         /**< the generators ran */
    CORE::CString scratchDir;
    CORE::CString::StringVector generatorsRun;
    CORE::CString::StringVector generatorsSkipped;          /**< named, but not run: they have effects other than writing files */
    UInt32 filesCompared;                                   /**< generated files that were compared with the tree */
    GUCEF::vector< CGeneratedFileDifference > differences;
    UInt64 revision;                                        /**< the revision of the project information it was generated from */

    CScratchGenerationResult( void );
};

/*-------------------------------------------------------------------------*/

/**
 *  Runs the generators on a scratch copy of the layout of the tree and compares what they wrote with what is in the tree,
 *  without writing to the tree. The scratch copy has, for each module dir, a dir with the files of the module dir that
 *  generators read (all files directly in the module dir but the ones the generators write), the others are made by
 *  the generators from the project information. The parameters of the generators that name a place in the tree are
 *  pointed to the same place in the scratch dir (those that name templates are not).
 *
 *  The generator "arduinocli" makes links and is not run. The others write plain files only.
 */
class GUCEF_PROJECTGEN_PUBLIC_CPP CScratchGeneration
{
    public:

    CScratchGeneration( void );
    ~CScratchGeneration();

    /** Whether the generator can be run on a scratch dir */
    static bool IsGeneratorSupported( const CORE::CString& generatorName );

    /**
     *  Generates into 'scratchDir', which is emptied first and must not be, be in, or hold, a root dir.
     *  @param params the params of the generators, as ProjectGenerator takes them; "outputDir" is the dir the aggregates are written to
     */
    bool Generate( const CIncrementalProjectInfo& info            ,
                   const CORE::CValueList& params                 ,
                   const CORE::CString::StringVector& generators  ,
                   const CORE::CString& scratchDir                ,
                   CScratchGenerationResult& result               ,
                   CORE::CString& problem                         ) const;

    /**
     *  Writes the generated files of the differences to the tree, each by replacing the file as a whole; nothing is deleted.
     *  With module dirs only the files in those module dirs and the files outside all module dirs are written.
     */
    static bool WriteDifferencesToTree( const CScratchGenerationResult& result          ,
                                        const CORE::CStringSet* onlyModuleDirs          ,
                                        CORE::CString::StringVector& writtenPaths       ,
                                        CORE::CString& problem                          );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PROJECTGEN_CSCRATCHGENERATION_H ? */
