/*
 *  AssetConverterLib: writes index files with the paths of a variant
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEREWRITER_H
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEREWRITER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEUSE_H
#include "AssetConverterLib_CPackBuildReferenceUse.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEUSE_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEUSE_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef ASSETCONVERTERLIB_MACROS_H
#include "AssetConverterLib_macros.h"
#define ASSETCONVERTERLIB_MACROS_H
#endif /* ASSETCONVERTERLIB_MACROS_H ? */

#ifndef ASSETCONVERTERLIB_ETYPES_H
#include "AssetConverterLib_ETypes.h"
#define ASSETCONVERTERLIB_ETYPES_H
#endif /* ASSETCONVERTERLIB_ETYPES_H ? */

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#include "AssetConverterLib_CPackProjectProblem.h"
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */

#ifndef ASSETCONVERTERLIB_CPACKBUILDREFERENCEEDIT_H
#include "AssetConverterLib_CPackBuildReferenceEdit.h"
#define ASSETCONVERTERLIB_CPACKBUILDREFERENCEEDIT_H
#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEEDIT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CPackBuildPathMap;
class CPackProject;
class CPackProjectIndex;

/*-------------------------------------------------------------------------*/

/**
 *  Writes a copy of an index file in which every reference has the path and name of its file in the packs of the variant.
 *  All other bytes stay as they are, so types, order and layout are kept. The source file is not changed.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildReferenceRewriter
{
    public:

    CPackBuildReferenceRewriter( void );

    ~CPackBuildReferenceRewriter();

    bool Rewrite( const CPackProject& project, const CPackProjectIndex& index, const CORE::CDynamicBuffer& source, const CPackBuildPathMap& pathMap, CORE::CDynamicBuffer& rewritten, TPackProjectProblemVector& problems ) const;

    /** A drawing, whose references need no declaration */
    bool RewriteDrawing( const CORE::CString& sourcePath, const CORE::CDynamicBuffer& source, const CPackBuildPathMap& pathMap, CORE::CDynamicBuffer& rewritten, TPackProjectProblemVector& problems ) const;

    /**
     *  What the references of the index file become with the path map, without the sizes and digests of the new files: a use per
     *  reference with "newValue", which stays empty for one that cannot be mapped or whose entry goes. False with a problem per fault
     */
    bool Describe( const CPackProject& project, const CPackProjectIndex& index, const CORE::CDynamicBuffer& source, const CPackBuildPathMap& pathMap, TPackBuildReferenceUseVector& uses, TPackProjectProblemVector& problems ) const;

    /** The edits in the order of their offsets; false when two overlap or one lies outside the file */
    static bool ApplyEdits( const CORE::CDynamicBuffer& source, const TPackBuildReferenceEditVector& edits, CORE::CDynamicBuffer& result );

    private:

    bool RewriteFile( const CPackProjectIndex& index, const CORE::CString& indexSourcePath, const CORE::CDynamicBuffer& source,
                      const CPackBuildPathMap& pathMap, CORE::CDynamicBuffer& rewritten, TPackProjectProblemVector& problems, TPackBuildReferenceUseVector* described = GUCEF_NULL ) const;

    CPackBuildReferenceRewriter( const CPackBuildReferenceRewriter& src );              /**< not implemented */
    CPackBuildReferenceRewriter& operator=( const CPackBuildReferenceRewriter& src );   /**< not implemented */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDREFERENCEREWRITER_H ? */
