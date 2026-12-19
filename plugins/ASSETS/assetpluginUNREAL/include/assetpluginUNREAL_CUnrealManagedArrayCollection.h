/*
 *  assetpluginUNREAL: a managed array collection of Chaos (FManagedArrayCollection): groups of arrays keyed by name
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALMANAGEDARRAYCOLLECTION_H
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALMANAGEDARRAYCOLLECTION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#include "assetpluginUNREAL_CUnrealArchiveReader.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALARCHIVEREADER_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALNAMETABLE_H
#include "assetpluginUNREAL_CUnrealNameTable.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALNAMETABLE_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALNAMETABLE_H ? */

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOFTOBJECTPATH_H
#include "assetpluginUNREAL_CUnrealSoftObjectPath.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOFTOBJECTPATH_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALSOFTOBJECTPATH_H ? */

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
 *  The arrays of a Chaos managed array collection as the package stores them (little endian): a version, the groups
 *  (name, version, size), then per attribute the name, the group, a value version, the array type, the group the values
 *  index ("None" or a group), the saved flag and, when saved, the array version and the array:
 *  - bulk arrays (element size, count, data): types 1 FVector3f, 2 FIntVector, 3 FVector2f, 5 int32, 6 bool, 9 float,
 *    10 16-byte vectors, 15 FGuid, 16 uint8, 35 FIntVector2, 50 8-byte end point pairs;
 *  - plain arrays (count, data): 4 FLinearColor, 53 FName, 54 FSoftObjectPath (index into the soft object path list of
 *    the package);
 *  - strings (count, FString per element): 8;
 *  - arrays of arrays (count, per element a count and the values): 14 TSet<int32>, 31 TArray<FVector2f>, 37 TArray<int32>,
 *    38 TArray<float>, 40 TArray<FVector3f>.
 *  Every attribute is kept, also the ones no converter knows, so no data of a collection is lost. An attribute of a type
 *  that is not known is accepted only when it is empty; otherwise Read() fails naming the type and the attribute.
 */
class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CUnrealManagedArrayCollection
{
    public:

    typedef GUCEF::vector< Float32 > TFloatVector;
    typedef GUCEF::vector< Int32 > TInt32Vector;
    typedef GUCEF::vector< UInt32 > TUInt32Vector;
    typedef GUCEF::vector< UInt8 > TUInt8Vector;

    /** The kinds of storage of an array type */
    enum EStorage
    {
        STORAGE_BULK = 0,
        STORAGE_PLAIN,
        STORAGE_STRINGS,
        STORAGE_ARRAYS,
        STORAGE_UNKNOWN
    };

    /**
     *  One attribute as the collection stores it: for arrays of arrays GetStarts() holds count + 1 offsets in elements
     *  into GetData(); names and soft object paths are text in GetStrings()
     */
    class GUCEF_ASSETPLUGIN_UNREAL_EXPORT_CPP CAttribute
    {
        public:

        CAttribute( void );

        const CORE::CString& GetGroup( void ) const;

        const CORE::CString& GetName( void ) const;

        /** The group the values index, empty for none */
        const CORE::CString& GetDependency( void ) const;

        Int32 GetType( void ) const;

        /** Elements of the attribute (entries of the group) */
        UInt32 GetCount( void ) const;

        /** Bytes of a value; for arrays of arrays of a value of the inner arrays */
        UInt32 GetElementSize( void ) const;

        bool IsArrayOfArrays( void ) const;

        /** The values as the package stores them (little endian) */
        const TUInt8Vector& GetData( void ) const;

        const TUInt32Vector& GetStarts( void ) const;

        const CORE::CString::StringVector& GetStrings( void ) const;

        private:

        friend class CUnrealManagedArrayCollection;

        CORE::CString m_group;
        CORE::CString m_name;
        CORE::CString m_dependency;
        Int32 m_type;
        UInt32 m_count;
        UInt32 m_elementSize;
        bool m_isArrayOfArrays;
        TUInt8Vector m_data;
        TUInt32Vector m_starts;
        CORE::CString::StringVector m_strings;
    };
    typedef GUCEF::vector< CAttribute > TAttributeVector;

    CUnrealManagedArrayCollection( void );

    void Clear( void );

    /**
     *  Reads one collection at the position of the reader. 'softPaths' is the soft object path list of the package (soft
     *  path attributes index it). False with the reason in 'error' when the data is damaged or holds an array of an unknown
     *  type with elements.
     */
    bool Read( CUnrealArchiveReader& reader, const CUnrealNameTable& names, const CUnrealSoftObjectPath::TSoftObjectPathVector& softPaths, CORE::CString& error );

    /** The version the collection starts with */
    Int32 GetVersion( void ) const;

    /** The size of the group, 0 when the collection has no such group */
    UInt32 GetGroupSize( const CORE::CString& group ) const;

    CORE::CString::StringVector GetGroups( void ) const;

    const TAttributeVector& GetAttributes( void ) const;

    const CAttribute* Find( const CORE::CString& group, const CORE::CString& name ) const;

    /** The values of a float attribute (types 1, 3, 9, 10, 4) with 'components' floats per element; false when the attribute is missing or of another size */
    bool GetFloats( const CORE::CString& group, const CORE::CString& name, UInt32 components, TFloatVector& out ) const;

    /** The values of an integer attribute (types 2, 5, 35, 50, and 6/16 as one value per byte) with 'components' integers per element */
    bool GetInts( const CORE::CString& group, const CORE::CString& name, UInt32 components, TInt32Vector& out ) const;

    /** An array of integer arrays (types 14, 37): the values of element e are values[ starts[ e ] .. starts[ e + 1 ] ) */
    bool GetIntArrays( const CORE::CString& group, const CORE::CString& name, TUInt32Vector& starts, TInt32Vector& values ) const;

    /** An array of float arrays (types 31, 38, 40): starts index elements of the inner arrays, values holds all their floats */
    bool GetFloatArrays( const CORE::CString& group, const CORE::CString& name, TUInt32Vector& starts, TFloatVector& values ) const;

    /** Strings (type 8), names (type 53) and soft object paths (type 54, as "/Package/Path.Asset") */
    bool GetStrings( const CORE::CString& group, const CORE::CString& name, CORE::CString::StringVector& out ) const;

    /** How an array type is stored and the size of one value (0 when the stream states it or the type is not known) */
    static EStorage GetStorage( Int32 type, UInt32& valueSize );

    private:

    bool ReadArray( CUnrealArchiveReader& reader, const CUnrealNameTable& names, const CUnrealSoftObjectPath::TSoftObjectPathVector& softPaths, CAttribute& attribute, CORE::CString& error );

    Int32 m_version;
    GUCEF::vector< CORE::CString > m_groupNames;
    TUInt32Vector m_groupSizes;
    TAttributeVector m_attributes;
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

#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALMANAGEDARRAYCOLLECTION_H ? */
