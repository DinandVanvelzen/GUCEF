/*
 *  AssetConverterLib: a problem of a pack project, a plan or a build, with a stable code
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

#ifndef ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H
#define ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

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

/**
 *  A problem of a pack project, a plan or a build. The code is stable, so that a script can react without reading the
 *  text.
 *  The codes are the constants below; a text never holds a secret or, in a build record, a path of the machine.
 */
class ASSETCONVERTERLIB_PUBLIC_CPP CPackProjectProblem
{
    public:

    static const CORE::CString CodeSchema;   /**< the document does not fit its schema */
    static const CORE::CString CodeVersion;   /**< the format version is not known */
    static const CORE::CString CodeSecretMember;   /**< the project holds a member that looks like a secret */
    static const CORE::CString CodeUnreadable;   /**< the file cannot be read */
    static const CORE::CString CodeDuplicateId;   /**< two entries have one id */
    static const CORE::CString CodeUnknownId;   /**< an id names nothing */
    static const CORE::CString CodePath;   /**< a path in the pack is not allowed */
    static const CORE::CString CodePathConflict;   /**< two entries of an output have one path */
    static const CORE::CString CodePathCase;   /**< two paths differ in letter case only */
    static const CORE::CString CodeItemOpen;   /**< a required item has no source */
    static const CORE::CString CodeItemChanged;   /**< the original changed */
    static const CORE::CString CodeItemUnavailable;   /**< the original cannot be had */
    static const CORE::CString CodeCodecMissing;   /**< no codec for the format is registered */
    static const CORE::CString CodeCookerMissing;   /**< no cooker for the engine is registered */
    static const CORE::CString CodeRuntimeCodec;   /**< the profile does not list the codec for the target */
    static const CORE::CString CodeProfile;   /**< the profile is missing, or its parents form a cycle */
    static const CORE::CString CodeLossySource;   /**< a lossy file is encoded with loss again */
    static const CORE::CString CodeReference;   /**< a reference of an index cannot be mapped */
    static const CORE::CString CodeStepFailed;   /**< a step failed */
    static const CORE::CString CodeKey;   /**< a key is missing or is not the one of the project */
    static const CORE::CString CodeLocked;   /**< a locked build found a difference */
    static const CORE::CString CodeRevision;   /**< the project changed since the revision a change is based on */
    static const CORE::CString CodeOutput;   /**< the output cannot be written or verified */

    CPackProjectProblem( void );

    TPackProblemSeverity GetSeverity( void ) const { return m_severity; }
    void SetSeverity( TPackProblemSeverity value ) { m_severity = value; }

    /** One of the codes */
    const CORE::CString& GetCode( void ) const { return m_code; }
    void SetCode( const CORE::CString& value ) { m_code = value; }

    /** For people */
    const CORE::CString& GetText( void ) const { return m_text; }
    void SetText( const CORE::CString& value ) { m_text = value; }

    /** The item, empty for none */
    const CORE::CString& GetItemId( void ) const { return m_itemId; }
    void SetItemId( const CORE::CString& value ) { m_itemId = value; }

    /** "<target>/<variant>", empty for all */
    const CORE::CString& GetVariant( void ) const { return m_variant; }
    void SetVariant( const CORE::CString& value ) { m_variant = value; }

    /** Where in a document: a JSON pointer, or "line <n>" of a table */
    const CORE::CString& GetPlace( void ) const { return m_place; }
    void SetPlace( const CORE::CString& value ) { m_place = value; }

    /** The path the problem is about, empty for none */
    const CORE::CString& GetPath( void ) const { return m_path; }
    void SetPath( const CORE::CString& value ) { m_path = value; }

    static CPackProjectProblem Make( EPackProblemSeverity severity, const CORE::CString& code, const CORE::CString& text, const CORE::CString& itemId = CORE::CString::Empty );

    static UInt32 CountErrors( const GUCEF::vector< CPackProjectProblem >& problems );

    bool Serialize( CORE::CDataNode& node ) const;

    bool Deserialize( const CORE::CDataNode& node );

    private:

    TPackProblemSeverity m_severity;
    CORE::CString m_code;
    CORE::CString m_text;
    CORE::CString m_itemId;
    CORE::CString m_variant;
    CORE::CString m_place;
    CORE::CString m_path;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CPackProjectProblem > TPackProjectProblemVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* ASSETCONVERTERLIB_CPACKPROJECTPROBLEM_H ? */
