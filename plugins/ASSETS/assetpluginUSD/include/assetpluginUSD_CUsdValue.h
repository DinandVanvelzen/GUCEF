/*
 *  assetpluginUSD: GUCEF asset converter plugin: USD import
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

#ifndef GUCEF_ASSETPLUGIN_USD_CUSDVALUE_H
#define GUCEF_ASSETPLUGIN_USD_CUSDVALUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETPLUGIN_USD_MACROS_H
#include "assetpluginUSD_macros.h"
#define GUCEF_ASSETPLUGIN_USD_MACROS_H
#endif /* GUCEF_ASSETPLUGIN_USD_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace USD {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One value of a USD layer, the same for the crate and the text format. The value keeps what the file states:
 *  the scalar type (a float3 stays a float3, a half stays a half), arrays, dictionaries, list operations, time samples,
 *  references, payloads and layer offsets. What a kind holds:
 *  - KIND_NUMERIC: bool, integers and reals as scalar, vector, quaternion (stored real first, then i, j, k) or matrix
 *    (row major), single or as an array; integers in the integer storage, reals in the real storage
 *  - KIND_TOKEN, KIND_STRING, KIND_ASSET_PATH, KIND_PATH, KIND_PATH_EXPRESSION: one string, or an array of them
 *  - KIND_SPECIFIER (0 def, 1 over, 2 class), KIND_PERMISSION (0 public, 1 private), KIND_VARIABILITY (0 varying,
 *    1 uniform): the number
 *  - KIND_DICTIONARY and KIND_VARIANT_SELECTIONS: keys with values, in file order
 *  - KIND_LIST_OP: the items of the six sections of a list operation (explicit, added, prepended, appended, deleted,
 *    ordered), items of one value kind
 *  - KIND_LIST: a list of values of one kind (the token vectors of a crate file)
 *  - KIND_TIME_SAMPLES: times with their values, a KIND_BLOCK value is a blocked sample
 *  - KIND_REFERENCE, KIND_PAYLOAD: asset path, prim path, layer offset and, for a reference, custom data
 *  - KIND_LAYER_OFFSET: offset and scale
 *  - KIND_RELOCATES: pairs of source and target path
 *  - KIND_SPLINE: the binary blob of the spline and the custom data per knot time
 *  - KIND_ARRAY_EDIT: the values array and the index array of an array edit
 */
class GUCEF_ASSETPLUGIN_USD_EXPORT_CPP CUsdValue
{
    public:

    enum EKind
    {
        KIND_NONE = 0,
        KIND_BLOCK,
        KIND_ANIMATION_BLOCK,
        KIND_NUMERIC,
        KIND_TOKEN,
        KIND_STRING,
        KIND_ASSET_PATH,
        KIND_PATH,
        KIND_PATH_EXPRESSION,
        KIND_SPECIFIER,
        KIND_PERMISSION,
        KIND_VARIABILITY,
        KIND_DICTIONARY,
        KIND_VARIANT_SELECTIONS,
        KIND_LIST_OP,
        KIND_LIST,
        KIND_TIME_SAMPLES,
        KIND_REFERENCE,
        KIND_PAYLOAD,
        KIND_LAYER_OFFSET,
        KIND_RELOCATES,
        KIND_SPLINE,
        KIND_ARRAY_EDIT
    };

    enum EScalarType
    {
        SCALAR_BOOL = 0,
        SCALAR_UCHAR,
        SCALAR_INT,
        SCALAR_UINT,
        SCALAR_INT64,
        SCALAR_UINT64,
        SCALAR_HALF,
        SCALAR_FLOAT,
        SCALAR_DOUBLE,
        SCALAR_TIMECODE
    };

    enum EShape
    {
        SHAPE_SCALAR = 0,
        SHAPE_VECTOR,
        SHAPE_QUATERNION,
        SHAPE_MATRIX
    };

    enum EListOpSection
    {
        LISTOP_EXPLICIT = 0,
        LISTOP_ADDED,
        LISTOP_PREPENDED,
        LISTOP_APPENDED,
        LISTOP_DELETED,
        LISTOP_ORDERED,
        LISTOP_SECTION_COUNT
    };

    CUsdValue( void );

    CUsdValue( const CUsdValue& src );

    ~CUsdValue();

    CUsdValue& operator=( const CUsdValue& src );

    void Clear( void );

    EKind GetKind( void ) const;

    bool IsNone( void ) const;

    /** Makes the value a block (a value that hides the values of weaker opinions) */
    void SetBlock( void );

    void SetAnimationBlock( void );

    /** Numeric */

    /**
     *  Makes the value an empty numeric value. 'dimension' is the number of components of a vector (2 to 4) or the
     *  rows of a matrix (2 to 4); it is ignored for scalars and quaternions
     */
    void SetNumeric( EScalarType scalarType, EShape shape, UInt32 dimension, bool isArray );

    EScalarType GetScalarType( void ) const;

    EShape GetShape( void ) const;

    UInt32 GetDimension( void ) const;

    /** The number of numbers of one element: 1 for a scalar, the dimension of a vector, 4 for a quaternion, rows squared for a matrix */
    UInt32 GetTupleSize( void ) const;

    bool IsArray( void ) const;

    /** The number of elements of an array, or of strings; 1 for a scalar */
    UInt32 GetElementCount( void ) const;

    /** True when the scalar type is bool or an integer type */
    bool HasIntegerStorage( void ) const;

    void AppendInt( Int64 value );

    void AppendReal( Float64 value );

    /** The number at 'index' counted over all elements (element * tuple size + component) */
    Int64 GetInt( UInt32 index ) const;

    Float64 GetReal( UInt32 index ) const;

    UInt32 GetNumberCount( void ) const;

    /** Strings, tokens, asset paths, paths */

    void SetString( EKind kind, const CORE::CString& value );

    void SetStringArray( EKind kind );

    void AppendString( const CORE::CString& value );

    const CORE::CString& GetString( UInt32 index = 0 ) const;

    /** Enumerations */

    void SetEnumeration( EKind kind, Int32 value );

    Int32 GetEnumeration( void ) const;

    /** Dictionaries and variant selections */

    void SetDictionary( void );

    void SetVariantSelections( void );

    void AddEntry( const CORE::CString& key, const CUsdValue& value );

    UInt32 GetEntryCount( void ) const;

    const CORE::CString& GetEntryKey( UInt32 index ) const;

    const CUsdValue& GetEntryValue( UInt32 index ) const;

    const CUsdValue* FindEntry( const CORE::CString& key ) const;

    /** List operations */

    void SetListOp( EKind itemKind, bool isExplicit );

    EKind GetItemKind( void ) const;

    bool IsListOpExplicit( void ) const;

    void AddListOpItem( EListOpSection section, const CUsdValue& item );

    UInt32 GetListOpItemCount( EListOpSection section ) const;

    const CUsdValue& GetListOpItem( EListOpSection section, UInt32 index ) const;

    /** Lists */

    void SetList( EKind itemKind );

    void AddListItem( const CUsdValue& item );

    UInt32 GetListItemCount( void ) const;

    const CUsdValue& GetListItem( UInt32 index ) const;

    /** Time samples */

    void SetTimeSamples( void );

    void AddTimeSample( Float64 time, const CUsdValue& value );

    UInt32 GetTimeSampleCount( void ) const;

    Float64 GetTimeSampleTime( UInt32 index ) const;

    const CUsdValue& GetTimeSampleValue( UInt32 index ) const;

    /** Layer offsets, references and payloads */

    void SetLayerOffset( Float64 offset, Float64 scale );

    /** 'kind' is KIND_REFERENCE or KIND_PAYLOAD; the custom data are those of a reference */
    void SetReference( EKind kind, const CORE::CString& assetPath, const CORE::CString& primPath, Float64 offset, Float64 scale );

    void SetCustomData( const CUsdValue& customData );

    /** The custom data of a reference, NULL when it has none */
    const CUsdValue* GetCustomData( void ) const;

    const CORE::CString& GetAssetPath( void ) const;

    const CORE::CString& GetPrimPath( void ) const;

    Float64 GetLayerOffsetOffset( void ) const;

    Float64 GetLayerOffsetScale( void ) const;

    /** Relocates */

    void SetRelocates( void );

    void AddRelocate( const CORE::CString& sourcePath, const CORE::CString& targetPath );

    UInt32 GetRelocateCount( void ) const;

    const CORE::CString& GetRelocateSource( UInt32 index ) const;

    const CORE::CString& GetRelocateTarget( UInt32 index ) const;

    /** Splines */

    void SetSpline( const GUCEF::vector< UInt8 >& blob );

    void AddSplineCustomData( Float64 time, const CUsdValue& customData );

    void GetSplineBlob( GUCEF::vector< UInt8 >& blob ) const;

    UInt32 GetSplineCustomDataCount( void ) const;

    Float64 GetSplineCustomDataTime( UInt32 index ) const;

    const CUsdValue& GetSplineCustomData( UInt32 index ) const;

    /** Array edits */

    void SetArrayEdit( const CUsdValue& values, const CUsdValue& indexes );

    const CUsdValue& GetArrayEditValues( void ) const;

    const CUsdValue& GetArrayEditIndexes( void ) const;

    /** Comparison and text */

    bool operator==( const CUsdValue& other ) const;

    bool operator!=( const CUsdValue& other ) const;

    /** A readable form for logs and test messages, close to the text format */
    CORE::CString ToDebugString( void ) const;

    private:

    void Reset( EKind kind );

    private:

    EKind m_kind;
    EKind m_itemKind;
    EScalarType m_scalarType;
    EShape m_shape;
    UInt32 m_dimension;
    bool m_isArray;
    bool m_isExplicit;
    GUCEF::vector< Float64 > m_reals;
    GUCEF::vector< Int64 > m_ints;
    GUCEF::vector< CORE::CString > m_strings;
    GUCEF::vector< CUsdValue > m_children;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace USD */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_USD_CUSDVALUE_H ? */
