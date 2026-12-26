/*
 *  AssetConverterLib: the result of a step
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H
#define ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H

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

#ifndef GUCEF_STL_H
#include "gucef_stl.h"
#define GUCEF_STL_H
#endif /* GUCEF_STL_H ? */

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

/** the result of a step */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildStepResult
{
    public:

    CPackBuildStepResult( void );

    bool IsSuccess( void ) const { return m_success; }
    void SetIsSuccess( bool value ) { m_success = value; }

    /** Below the output folder, the main file first */
    const CORE::CString::StringVector& GetFiles( void ) const { return m_files; }
    CORE::CString::StringVector& GetFiles( void ) { return m_files; }

    const CORE::CString& GetMainFile( void ) const { return m_mainFile; }
    void SetMainFile( const CORE::CString& value ) { m_mainFile = value; }

    /** "colour", "normal", "music", "speech", "effect", "video", "model", "data" */
    const CORE::CString& GetContentClass( void ) const { return m_contentClass; }
    void SetContentClass( const CORE::CString& value ) { m_contentClass = value; }

    /** Bits per pixel or kilobits per second, 0 when it says nothing */
    Float64 GetReachedRate( void ) const { return m_reachedRate; }
    void SetReachedRate( Float64 value ) { m_reachedRate = value; }

    /** What is worth knowing: size, channels, duration */
    const CORE::CDataNode& GetDetails( void ) const { return m_details; }
    CORE::CDataNode& GetDetails( void ) { return m_details; }
    void SetDetails( const CORE::CDataNode& value ) { m_details = value; }

    const TPackProjectProblemVector& GetProblems( void ) const { return m_problems; }
    TPackProjectProblemVector& GetProblems( void ) { return m_problems; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    bool m_success;
    CORE::CString::StringVector m_files;
    CORE::CString m_mainFile;
    CORE::CString m_contentClass;
    Float64 m_reachedRate;
    CORE::CDataNode m_details;
    TPackProjectProblemVector m_problems;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildStepResult > TPackBuildStepResultVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEPRESULT_H ? */
