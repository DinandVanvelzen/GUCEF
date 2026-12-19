/*
 *  assetpluginUNREAL: Reads the hierarchy (RigHierarchy export) of a Control Rig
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGHIERARCHYREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGHIERARCHYREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H
#include "assetpluginUNREAL_CUnrealRigVMModel.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGVMMODEL_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#include "assetpluginUNREAL_macros.h"
#define GUCEF_ASSETPLUGIN_UNREAL_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CUnrealArchiveReader;
class CIUnrealOodleProvider;

/**
 *  Reads the native serialisation of a RigHierarchy export (URigHierarchy::Load) into the hierarchy elements of a RigVM
 *  model. The layout follows the ControlRig custom version of the package (FControlRigObjectVersion):
 *  - from 33: a flag for a compressed element archive; from 35 the serialisation settings (version, flags for compact
 *    transforms and for which of the local/global and initial/current transforms are stored); a compressed archive holds
 *    its own name list (names are indices into it) and Oodle compressed bytes;
 *  - the element count and the element keys (type and name); before 32 the static data of an element follows its key,
 *    from 32 all keys come first and the static data of every element follows;
 *  - static data per element: the key again, metadata (20 to 27), the transforms current local/global then initial
 *    local/global (FTransform of doubles and a dirty flag; compact forms from 35), then by type: bone type name; null and
 *    control the parent count (and the parent cache before 14); control settings, offset and shape transforms and the
 *    preferred euler angles (from 19); curve the value; and so on per element type;
 *  - per element the parents: one key for single parent elements, key, weights (and a label from 37) per parent of multi
 *    parent elements;
 *  - name and parent maps (from 25), metadata (from 28) and components (from 34).
 *  The whole export is read and must be used exactly. Versions before 7 (the hierarchy container of UE 4) and from 45 (the
 *  topology split) are refused with the version in the error.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealRigHierarchyReader
{
    public:

    static const Int32 OldestVersion = 7;           /**< RigHierarchyV2 */
    static const Int32 NewestVersion = 44;          /**< RigHierarchySocketSettings */

    CUnrealRigHierarchyReader( void );

    ~CUnrealRigHierarchyReader();

    /** The provider of Oodle decompression for compressed element archives; NULL: such archives fail with a reason */
    void SetOodleProvider( CIUnrealOodleProvider* provider );

    /** Reads the RigHierarchy export; false with the reason in GetError() for a layout this reader does not know */
    bool Read( CUnrealPackage& package, UInt32 exportIndex, CUnrealRigVMModel::THierarchyElementVector& out );

    const CORE::CString& GetError( void ) const;

    /** The ControlRig custom version of the package, -1 when it states none */
    Int32 GetVersion( void ) const;

    /** The RigHierarchy export within an export (the Control Rig blueprint), -1 for none */
    static Int32 FindHierarchyExport( const CUnrealPackage& package, UInt32 ownerExport );

    private:

    CUnrealRigHierarchyReader( const CUnrealRigHierarchyReader& src );              /**< not implemented */
    CUnrealRigHierarchyReader& operator=( const CUnrealRigHierarchyReader& src );   /**< not implemented */

    bool ReadElements( CUnrealArchiveReader& reader, CUnrealRigVMModel::THierarchyElementVector& out );
    bool ReadStatic( CUnrealArchiveReader& reader, CUnrealRigVMModel::SHierarchyElement& element, UInt32& parentCount );
    bool ReadParents( CUnrealArchiveReader& reader, CUnrealRigVMModel::SHierarchyElement& element, UInt32 parentCount );
    bool ReadTail( CUnrealArchiveReader& reader );
    bool ReadControlSettings( CUnrealArchiveReader& reader, CUnrealRigVMModel::SHierarchyElement& element );
    bool ReadTransformSet( CUnrealArchiveReader& reader, CORE::CString& initial, bool& isInitialGlobal );
    bool ReadComputedTransform( CUnrealArchiveReader& reader, CORE::CString& text );
    bool ReadFullTransform( CUnrealArchiveReader& reader, CORE::CString& text );
    bool ReadName( CUnrealArchiveReader& reader, CORE::CString& name );
    bool ReadKey( CUnrealArchiveReader& reader, CORE::CString& type, CORE::CString& name );
    bool SkipMetadataValue( CUnrealArchiveReader& reader, const CORE::CString& typeName );

    private:

    CIUnrealOodleProvider* m_oodle;
    CUnrealPackage* m_package;
    Int32 m_version;
    bool m_isCompact;
    bool m_hasLocal;
    bool m_hasGlobal;
    bool m_hasInitial;
    bool m_hasCurrent;
    bool m_isCompressedNames;
    CORE::CString::StringVector m_uniqueNames;
    CORE::CString m_error;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALRIGHIERARCHYREADER_H ? */
