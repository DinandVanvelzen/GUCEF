/*
 *  AssetConverterLib: a step of a build plan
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

#ifndef ASSETCONVERTERLIB_CPACKBUILDSTEP_H
#define ASSETCONVERTERLIB_CPACKBUILDSTEP_H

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

#ifndef ASSETCONVERTERLIB_EPACKTYPES_H
#include "AssetConverterLib_EPackTypes.h"
#define ASSETCONVERTERLIB_EPACKTYPES_H
#endif /* ASSETCONVERTERLIB_EPACKTYPES_H ? */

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

/** A step of a plan: an operation with its effective settings and its inputs. Two steps with one key are one step. */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackBuildStep
{
    public:

    static const CORE::CString OperationSource;
    static const CORE::CString OperationFetch;
    static const CORE::CString OperationConvert;
    static const CORE::CString OperationCook;
    static const CORE::CString OperationImage;
    static const CORE::CString OperationTexture;
    static const CORE::CString OperationAudio;
    static const CORE::CString OperationVideo;
    static const CORE::CString OperationCopy;
    static const CORE::CString OperationRewrite;
    static const CORE::CString OperationPack;

    CPackBuildStep( void );

    /** Unique in the plan */
    const CORE::CString& GetId( void ) const { return m_id; }
    void SetId( const CORE::CString& value ) { m_id = value; }

    const CORE::CString& GetOperation( void ) const { return m_operation; }
    void SetOperation( const CORE::CString& value ) { m_operation = value; }

    const CORE::CString& GetItemId( void ) const { return m_itemId; }
    void SetItemId( const CORE::CString& value ) { m_itemId = value; }

    /** Ids of steps */
    const CORE::CString::StringVector& GetInputSteps( void ) const { return m_inputSteps; }
    CORE::CString::StringVector& GetInputSteps( void ) { return m_inputSteps; }

    /** VFS paths that are inputs beside the results of steps */
    const CORE::CString::StringVector& GetInputFiles( void ) const { return m_inputFiles; }
    CORE::CString::StringVector& GetInputFiles( void ) { return m_inputFiles; }

    /** "<target>/<variant>" of every variant that uses the result */
    const CORE::CString::StringVector& GetVariants( void ) const { return m_variants; }
    CORE::CString::StringVector& GetVariants( void ) { return m_variants; }
    void SetVariants( const CORE::CString::StringVector& value ) { m_variants = value; }

    /** Effective */
    const CORE::CDataNode& GetSettings( void ) const { return m_settings; }
    CORE::CDataNode& GetSettings( void ) { return m_settings; }
    void SetSettings( const CORE::CDataNode& value ) { m_settings = value; }

    /** 64 hex digits; empty while an input has no digest yet */
    const CORE::CString& GetKey( void ) const { return m_key; }
    CORE::CString& GetKey( void ) { return m_key; }
    void SetKey( const CORE::CString& value ) { m_key = value; }

    /** What the key is made of, to tell why a step runs again */
    const CORE::CDataNode& GetKeyParts( void ) const { return m_keyParts; }
    CORE::CDataNode& GetKeyParts( void ) { return m_keyParts; }
    void SetKeyParts( const CORE::CDataNode& value ) { m_keyParts = value; }

    TPackBuildStepState GetState( void ) const { return m_state; }
    void SetState( TPackBuildStepState value ) { m_state = value; }

    /** Why it runs, is blocked or failed */
    const CORE::CString& GetReason( void ) const { return m_reason; }
    void SetReason( const CORE::CString& value ) { m_reason = value; }

    /** Where an existing result is */
    const CORE::CString& GetResultVfsFolder( void ) const { return m_resultVfsFolder; }
    void SetResultVfsFolder( const CORE::CString& value ) { m_resultVfsFolder = value; }

    /** Relative to the folder, the main file first */
    const CORE::CString::StringVector& GetResultFiles( void ) const { return m_resultFiles; }
    void SetResultFiles( const CORE::CString::StringVector& value ) { m_resultFiles = value; }

    /** 0 when it is not known */
    UInt64 GetEstimatedSize( void ) const { return m_estimatedSize; }
    void SetEstimatedSize( UInt64 value ) { m_estimatedSize = value; }

    /** Of the last run */
    UInt64 GetDurationInMs( void ) const { return m_durationInMs; }
    void SetDurationInMs( UInt64 value ) { m_durationInMs = value; }

    bool IsPinned( void ) const { return m_pinned; }
    void SetIsPinned( bool value ) { m_pinned = value; }

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    CORE::CString m_id;
    CORE::CString m_operation;
    CORE::CString m_itemId;
    CORE::CString::StringVector m_inputSteps;
    CORE::CString::StringVector m_inputFiles;
    CORE::CString::StringVector m_variants;
    CORE::CDataNode m_settings;
    CORE::CString m_key;
    CORE::CDataNode m_keyParts;
    TPackBuildStepState m_state;
    CORE::CString m_reason;
    CORE::CString m_resultVfsFolder;
    CORE::CString::StringVector m_resultFiles;
    UInt64 m_estimatedSize;
    UInt64 m_durationInMs;
    bool m_pinned;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackBuildStep > TPackBuildStepVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKBUILDSTEP_H ? */
