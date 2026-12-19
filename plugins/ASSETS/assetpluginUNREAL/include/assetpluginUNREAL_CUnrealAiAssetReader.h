/*
 *  assetpluginUNREAL: base of the readers of the AI assets of Unreal: behavior trees, blackboards and environment queries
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef ASSETCONVERTERLIB_CASSETREFERENCE_H
#include "AssetConverterLib_CAssetReference.h"
#define ASSETCONVERTERLIB_CASSETREFERENCE_H
#endif /* ASSETCONVERTERLIB_CASSETREFERENCE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#include "assetpluginUNREAL_CUnrealPackage.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALPACKAGE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#include "assetpluginUNREAL_CUnrealObjectPathResolver.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALOBJECTPATHRESOLVER_H ? */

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

/**
 *  What the readers of the AI assets (AIModule of Unreal) share: reading the tagged properties of an export, following the
 *  references to the sub objects of the package and to other packages of the pack, and collecting the error, the notes and
 *  the files that the asset refers to.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealAiAssetReader
{
    public:

    /** The package holds the asset, the resolver finds the packages of the assets that it refers to */
    CUnrealAiAssetReader( CUnrealPackage& package, const CUnrealObjectPathResolver& resolver );

    virtual ~CUnrealAiAssetReader();

    const CORE::CString& GetError( void ) const;

    /** What was left out or changed on the way, once per case */
    const CORE::CString::StringVector& GetNotes( void ) const;

    /** The packages of the assets that the asset refers to */
    const ASSETCONVERTER::CAssetReference::TReferenceVector& GetReferences( void ) const;

    /** "EBTFlowAbortMode::Self" gives "Self", "None" gives the empty text */
    static CORE::CString StripEnum( const CORE::CString& text );

    /** The name of an object that a path names: "/Game/AI/BB_Wolf.BB_Wolf" gives "BB_Wolf", "/Script/AIModule.BTTask_Wait" gives "BTTask_Wait" */
    static CORE::CString GetNameOfPath( const CORE::CString& path );

    protected:

    CUnrealPackage& GetPackage( void ) const;

    const CUnrealObjectPathResolver& GetResolver( void ) const;

    void SetError( const CORE::CString& error );

    void AddNote( const CORE::CString& note );

    void AddReference( const CORE::CString& vfsPath, const CORE::CString& original );

    /** The tagged properties of an export; false when they cannot be read (the error is set) */
    bool ReadProperties( UInt32 exportIndex, const CORE::CString& className, CORE::CDataNode& root );

    /** The index of the export that a reference property names, false for a null reference or one that is not an object of this package */
    bool GetExportOfReference( const CORE::CDataNode* reference, UInt32& exportIndex ) const;

    /** The class name of the export that a reference property names and its tagged properties; false when it is none or cannot be read */
    bool ReadReferencedExport( const CORE::CDataNode* reference, UInt32& exportIndex, CORE::CString& className, CORE::CDataNode& root );

    /** The name of the object that a reference property names (the import or export it points at), empty for a null reference */
    CORE::CString GetNameOfReference( const CORE::CDataNode* reference ) const;

    /** The object path of a reference to another package, empty for a null reference or a reference to an object of this package */
    CORE::CString GetPathOfReference( const CORE::CDataNode* reference ) const;

    /**
     *  The file of the pack that holds the package of a reference to another package, with the reference recorded; false and
     *  empty when the package is not in the pack (engine content, content that was not delivered)
     */
    bool ResolvePackageOfReference( const CORE::CDataNode* reference, CORE::CString& vfsPath );

    private:

    CUnrealAiAssetReader( const CUnrealAiAssetReader& src );              /**< not implemented */
    CUnrealAiAssetReader& operator=( const CUnrealAiAssetReader& src );   /**< not implemented */

    private:

    CUnrealPackage* m_package;
    const CUnrealObjectPathResolver* m_resolver;
    CORE::CString m_error;
    CORE::CString::StringVector m_notes;
    ASSETCONVERTER::CAssetReference::TReferenceVector m_references;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALAIASSETREADER_H ? */
