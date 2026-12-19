/*
 *  assetpluginUSD_TestApp: Test application for the USD plugin of the asset converter (assetpluginUSD)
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

#include <string.h>

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "assetpluginUSD_CUsdPath.h"
#include "assetpluginUSD_CUsdValue.h"
#include "assetpluginUSD_CUsdSpec.h"
#include "assetpluginUSD_CUsdLayer.h"
#include "assetpluginUSD_CUsdCrateTypes.h"
#include "assetpluginUSD_CUsdValueRep.h"

#include "TestUsdSupport.h"
#include "TestUsdModel.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETPLUGIN::USD;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------*/

void
PerformUsdModelTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "assetpluginUSD.Model" );

    GUCEF_TESTFW_TESTCASE( "Model: paths are built, taken apart and ordered like the paths of a layer" )
    try
    {
        const CUsdPath root = CUsdPath::AbsoluteRoot();
        ASSERT_TRUE( root.IsAbsoluteRoot() && !root.IsEmpty() && !root.IsPrimPath() && !root.IsPropertyPath() );
        ASSERT_TRUE( CUsdPath().IsEmpty() );

        const CUsdPath world = root.AppendChild( "World" );
        ASSERT_TRUE( "/World" == world.GetText() && world.IsPrimPath() && !world.IsPropertyPath() );
        ASSERT_TRUE( "World" == world.GetName() && world.GetParentPath().IsAbsoluteRoot() );

        const CUsdPath mesh = world.AppendChild( "Mesh" );
        ASSERT_TRUE( "/World/Mesh" == mesh.GetText() && mesh.GetParentPath() == world && "Mesh" == mesh.GetName() );

        const CUsdPath points = mesh.AppendProperty( "points" );
        ASSERT_TRUE( "/World/Mesh.points" == points.GetText() && points.IsPropertyPath() && !points.IsPrimPath() );
        ASSERT_TRUE( "points" == points.GetName() && points.GetParentPath() == mesh );

        // the namespace of a property is part of its name
        const CUsdPath namespaced = mesh.AppendProperty( "primvars:st" );
        ASSERT_TRUE( "primvars:st" == namespaced.GetName() && namespaced.GetParentPath() == mesh );

        // variant selections: the variant element follows the prim directly, the prims below it follow the closing brace
        const CUsdPath variant = mesh.AppendElementToken( "{look=red}" );
        ASSERT_TRUE( "/World/Mesh{look=red}" == variant.GetText() && variant.IsPrimPath() && variant.GetParentPath() == mesh );
        const CUsdPath inVariant = variant.AppendChild( "Inner" );
        ASSERT_TRUE( "/World/Mesh{look=red}Inner" == inVariant.GetText() && inVariant.GetParentPath() == variant && "Inner" == inVariant.GetName() );
        ASSERT_TRUE( mesh.AppendElementToken( "Plain" ) == mesh.AppendChild( "Plain" ) );

        // names with characters outside ASCII are kept
        const CUsdPath utf8 = root.AppendChild( "Pr\xC3\xA9" "fab" );
        ASSERT_TRUE( "Pr\xC3\xA9" "fab" == utf8.GetName() && utf8.GetParentPath().IsAbsoluteRoot() );
        const CUsdPath utf8Property = utf8.AppendProperty( "\xC3\xA9" "x" );
        ASSERT_TRUE( "\xC3\xA9" "x" == utf8Property.GetName() && utf8Property.GetParentPath() == utf8 );

        // the equality and the order
        ASSERT_TRUE( world == CUsdPath( "/World" ) && world != mesh && world < mesh && !( mesh < world ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: numeric values keep their type, shape, dimension and numbers, as integers or as reals" )
    try
    {
        CUsdValue count = UsdInt( CUsdValue::SCALAR_INT, -5 );
        ASSERT_TRUE( CUsdValue::KIND_NUMERIC == count.GetKind() && CUsdValue::SCALAR_INT == count.GetScalarType() && !count.IsArray() );
        ASSERT_TRUE( count.HasIntegerStorage() && 1 == count.GetNumberCount() && -5 == count.GetInt( 0 ) && 1 == count.GetElementCount() );

        CUsdValue half = UsdReal( CUsdValue::SCALAR_HALF, 0.5 );
        ASSERT_TRUE( !half.HasIntegerStorage() && 0.5 == half.GetReal( 0 ) );

        CUsdValue position = UsdVector( CUsdValue::SCALAR_FLOAT, 3, 1, 2, 3 );
        ASSERT_TRUE( CUsdValue::SHAPE_VECTOR == position.GetShape() && 3 == position.GetDimension() && 3 == position.GetTupleSize() );
        ASSERT_TRUE( 3 == position.GetNumberCount() && 1 == position.GetElementCount() && 2.0 == position.GetReal( 1 ) );

        CUsdValue array = UsdNumberArray( CUsdValue::SCALAR_DOUBLE, 10, 100, 0.25 );
        ASSERT_TRUE( array.IsArray() && 10 == array.GetElementCount() && 102.25 == array.GetReal( 9 ) );

        CUsdValue matrix;
        matrix.SetNumeric( CUsdValue::SCALAR_DOUBLE, CUsdValue::SHAPE_MATRIX, 4, false );
        for ( UInt32 i=0; i<16; ++i )
            matrix.AppendReal( i % 5 == 0 ? 1.0 : 0.0 );
        ASSERT_TRUE( 16 == matrix.GetTupleSize() && 1 == matrix.GetElementCount() );

        CUsdValue quaternion;
        quaternion.SetNumeric( CUsdValue::SCALAR_FLOAT, CUsdValue::SHAPE_QUATERNION, 4, false );
        ASSERT_TRUE( 4 == quaternion.GetTupleSize() );

        // equal values are equal, different types or numbers are not
        ASSERT_TRUE( count == UsdInt( CUsdValue::SCALAR_INT, -5 ) );
        ASSERT_TRUE( count != UsdInt( CUsdValue::SCALAR_INT, 5 ) );
        ASSERT_TRUE( count != UsdInt( CUsdValue::SCALAR_INT64, -5 ) );
        ASSERT_TRUE( position != UsdVector( CUsdValue::SCALAR_FLOAT, 3, 1, 2, 4 ) );
        ASSERT_TRUE( position != UsdVector( CUsdValue::SCALAR_DOUBLE, 3, 1, 2, 3 ) );
        ASSERT_TRUE( array != UsdNumberArray( CUsdValue::SCALAR_DOUBLE, 9, 100, 0.25 ) );

        // copies are independent
        CUsdValue copy = array;
        ASSERT_TRUE( copy == array );
        copy.AppendReal( 1.0 );
        ASSERT_TRUE( copy != array && 10 == array.GetElementCount() );

        // an index outside the numbers gives 0, not a read outside the vector
        ASSERT_TRUE( 0 == count.GetInt( 7 ) && 0.0 == half.GetReal( 7 ) );

        count.Clear();
        ASSERT_TRUE( count.IsNone() && CUsdValue::KIND_NONE == count.GetKind() );
        ASSERT_FALSE( array.ToDebugString().IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: strings, tokens, asset paths, enumerations and the value blocks" )
    try
    {
        CUsdValue token = UsdToken( "Mesh" );
        ASSERT_TRUE( CUsdValue::KIND_TOKEN == token.GetKind() && "Mesh" == token.GetString() && 1 == token.GetElementCount() );
        ASSERT_TRUE( token != UsdString( "Mesh" ) && token == UsdToken( "Mesh" ) );
        ASSERT_TRUE( UsdAsset( "./a.usd" ) != UsdString( "./a.usd" ) );

        CUsdValue names;
        names.SetStringArray( CUsdValue::KIND_TOKEN );
        names.AppendString( "a" );
        names.AppendString( "b" );
        ASSERT_TRUE( names.IsArray() && 2 == names.GetElementCount() && "b" == names.GetString( 1 ) );

        CUsdValue specifier;
        specifier.SetEnumeration( CUsdValue::KIND_SPECIFIER, 2 );
        ASSERT_TRUE( CUsdValue::KIND_SPECIFIER == specifier.GetKind() && 2 == specifier.GetEnumeration() );
        CUsdValue variability;
        variability.SetEnumeration( CUsdValue::KIND_VARIABILITY, 1 );
        ASSERT_TRUE( variability != specifier );

        CUsdValue block;
        block.SetBlock();
        CUsdValue animationBlock;
        animationBlock.SetAnimationBlock();
        ASSERT_TRUE( CUsdValue::KIND_BLOCK == block.GetKind() && CUsdValue::KIND_ANIMATION_BLOCK == animationBlock.GetKind() && block != animationBlock );
        ASSERT_TRUE( CUsdValue().IsNone() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: dictionaries and variant selections keep the order of the entries and find them by key" )
    try
    {
        CUsdValue dictionary;
        dictionary.SetDictionary();
        dictionary.AddEntry( "a", UsdInt( CUsdValue::SCALAR_INT, 1 ) );
        dictionary.AddEntry( "b", UsdString( "two" ) );
        CUsdValue nested;
        nested.SetDictionary();
        nested.AddEntry( "inner", UsdBool( true ) );
        dictionary.AddEntry( "c", nested );
        ASSERT_TRUE( 3 == dictionary.GetEntryCount() && "b" == dictionary.GetEntryKey( 1 ) );
        ASSERT_TRUE( GUCEF_NULL != dictionary.FindEntry( "a" ) && 1 == dictionary.FindEntry( "a" )->GetInt( 0 ) );
        ASSERT_TRUE( GUCEF_NULL == dictionary.FindEntry( "missing" ) );
        ASSERT_TRUE( GUCEF_NULL != dictionary.FindEntry( "c" ) && GUCEF_NULL != dictionary.FindEntry( "c" )->FindEntry( "inner" ) );

        CUsdValue selections;
        selections.SetVariantSelections();
        selections.AddEntry( "look", UsdString( "red" ) );
        ASSERT_TRUE( CUsdValue::KIND_VARIANT_SELECTIONS == selections.GetKind() && selections != dictionary );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: list operations keep their items per section, in order" )
    try
    {
        CUsdValue listOp;
        listOp.SetListOp( CUsdValue::KIND_PATH, false );
        ASSERT_TRUE( CUsdValue::KIND_LIST_OP == listOp.GetKind() && CUsdValue::KIND_PATH == listOp.GetItemKind() && !listOp.IsListOpExplicit() );
        CUsdValue item;
        item.SetString( CUsdValue::KIND_PATH, "/A" );
        listOp.AddListOpItem( CUsdValue::LISTOP_APPENDED, item );
        item.SetString( CUsdValue::KIND_PATH, "/B" );
        listOp.AddListOpItem( CUsdValue::LISTOP_PREPENDED, item );
        item.SetString( CUsdValue::KIND_PATH, "/C" );
        listOp.AddListOpItem( CUsdValue::LISTOP_APPENDED, item );
        item.SetString( CUsdValue::KIND_PATH, "/D" );
        listOp.AddListOpItem( CUsdValue::LISTOP_DELETED, item );
        ASSERT_TRUE( 0 == listOp.GetListOpItemCount( CUsdValue::LISTOP_EXPLICIT ) && 1 == listOp.GetListOpItemCount( CUsdValue::LISTOP_PREPENDED ) );
        ASSERT_TRUE( 2 == listOp.GetListOpItemCount( CUsdValue::LISTOP_APPENDED ) && 1 == listOp.GetListOpItemCount( CUsdValue::LISTOP_DELETED ) );
        ASSERT_TRUE( "/B" == listOp.GetListOpItem( CUsdValue::LISTOP_PREPENDED, 0 ).GetString() );
        ASSERT_TRUE( "/A" == listOp.GetListOpItem( CUsdValue::LISTOP_APPENDED, 0 ).GetString() && "/C" == listOp.GetListOpItem( CUsdValue::LISTOP_APPENDED, 1 ).GetString() );
        ASSERT_TRUE( "/D" == listOp.GetListOpItem( CUsdValue::LISTOP_DELETED, 0 ).GetString() );

        CUsdValue explicitOp;
        explicitOp.SetListOp( CUsdValue::KIND_PATH, true );
        ASSERT_TRUE( explicitOp.IsListOpExplicit() && explicitOp != listOp );

        CUsdValue list;
        list.SetList( CUsdValue::KIND_TOKEN );
        list.AddListItem( UsdToken( "x" ) );
        list.AddListItem( UsdToken( "y" ) );
        ASSERT_TRUE( 2 == list.GetListItemCount() && "y" == list.GetListItem( 1 ).GetString() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: time samples, references, layer offsets, relocates, splines and array edits" )
    try
    {
        CUsdValue samples;
        samples.SetTimeSamples();
        samples.AddTimeSample( 1.0, UsdReal( CUsdValue::SCALAR_DOUBLE, 10.0 ) );
        samples.AddTimeSample( 2.5, UsdReal( CUsdValue::SCALAR_DOUBLE, 20.0 ) );
        ASSERT_TRUE( 2 == samples.GetTimeSampleCount() && 2.5 == samples.GetTimeSampleTime( 1 ) && 10.0 == samples.GetTimeSampleValue( 0 ).GetReal( 0 ) );

        CUsdValue reference;
        reference.SetReference( CUsdValue::KIND_REFERENCE, "./a.usd", "/Prim", 5.0, 2.0 );
        ASSERT_TRUE( "./a.usd" == reference.GetAssetPath() && "/Prim" == reference.GetPrimPath() && 5.0 == reference.GetLayerOffsetOffset() && 2.0 == reference.GetLayerOffsetScale() );
        ASSERT_TRUE( GUCEF_NULL == reference.GetCustomData() );
        CUsdValue customData;
        customData.SetDictionary();
        customData.AddEntry( "k", UsdInt( CUsdValue::SCALAR_INT, 3 ) );
        reference.SetCustomData( customData );
        ASSERT_TRUE( GUCEF_NULL != reference.GetCustomData() && *reference.GetCustomData() == customData );
        CUsdValue payload;
        payload.SetReference( CUsdValue::KIND_PAYLOAD, "./a.usd", "/Prim", 0.0, 1.0 );
        ASSERT_TRUE( payload != reference );

        CUsdValue offset;
        offset.SetLayerOffset( 3.0, 0.5 );
        ASSERT_TRUE( CUsdValue::KIND_LAYER_OFFSET == offset.GetKind() && 3.0 == offset.GetLayerOffsetOffset() && 0.5 == offset.GetLayerOffsetScale() );

        CUsdValue relocates;
        relocates.SetRelocates();
        relocates.AddRelocate( "/A", "/B" );
        relocates.AddRelocate( "/C", "/D" );
        ASSERT_TRUE( 2 == relocates.GetRelocateCount() && "/C" == relocates.GetRelocateSource( 1 ) && "/D" == relocates.GetRelocateTarget( 1 ) );

        GUCEF::vector< UInt8 > blob;
        for ( UInt8 i=0; i<10; ++i )
            blob.push_back( i * 3 );
        CUsdValue spline;
        spline.SetSpline( blob );
        spline.AddSplineCustomData( 4.0, customData );
        GUCEF::vector< UInt8 > blobBack;
        spline.GetSplineBlob( blobBack );
        ASSERT_TRUE( blob == blobBack && 1 == spline.GetSplineCustomDataCount() && 4.0 == spline.GetSplineCustomDataTime( 0 ) && spline.GetSplineCustomData( 0 ) == customData );

        CUsdValue edit;
        edit.SetArrayEdit( UsdNumberArray( CUsdValue::SCALAR_INT, 3, 1, 1 ), UsdNumberArray( CUsdValue::SCALAR_INT, 2, 0, 5 ) );
        ASSERT_TRUE( 3 == edit.GetArrayEditValues().GetElementCount() && 2 == edit.GetArrayEditIndexes().GetElementCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: specs hold fields by name, replace a field that is set again, and compare" )
    try
    {
        CUsdSpec spec;
        spec.SetSpecType( CUsdSpec::SPECTYPE_PRIM );
        ASSERT_TRUE( CUsdSpec::SPECTYPE_PRIM == spec.GetSpecType() && 0 == spec.GetFieldCount() );
        spec.SetField( "typeName", UsdToken( "Mesh" ) );
        spec.SetField( "kind", UsdToken( "component" ) );
        ASSERT_TRUE( 2 == spec.GetFieldCount() && "typeName" == spec.GetFieldName( 0 ) && spec.HasField( "kind" ) && !spec.HasField( "missing" ) );
        spec.SetField( "typeName", UsdToken( "Xform" ) );
        ASSERT_TRUE( 2 == spec.GetFieldCount() && "Xform" == spec.FindField( "typeName" )->GetString() );
        ASSERT_TRUE( GUCEF_NULL == spec.FindField( "missing" ) );

        CUsdSpec other = spec;
        ASSERT_TRUE( other == spec );
        other.SetField( "kind", UsdToken( "group" ) );
        ASSERT_FALSE( other == spec );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: a layer finds specs by path, lists children and fields, and tells how two layers differ" )
    try
    {
        CUsdLayer layer;
        UsdStartLayer( layer );
        UsdAddPrim( layer, "/World", 0, "Xform" );
        UsdAddPrim( layer, "/World/A", 0, "Mesh" );
        UsdAddPrim( layer, "/World/B", 1, "" );
        UsdAddAttribute( layer, "/World/A", "size", "double", UsdReal( CUsdValue::SCALAR_DOUBLE, 2.0 ) );
        ASSERT_TRUE( 5 == layer.GetSpecCount() );
        ASSERT_TRUE( layer.HasSpec( CUsdPath( "/World/A" ) ) && !layer.HasSpec( CUsdPath( "/World/C" ) ) );
        ASSERT_TRUE( GUCEF_NULL != layer.FindSpec( CUsdPath( "/World/A.size" ) ) && CUsdSpec::SPECTYPE_ATTRIBUTE == layer.FindSpec( CUsdPath( "/World/A.size" ) )->GetSpecType() );

        CORE::CString::StringVector children;
        layer.GetChildren( CUsdPath( "/World" ), children );
        ASSERT_TRUE( 2 == children.size() && "A" == children[ 0 ] && "B" == children[ 1 ] );
        layer.GetChildren( CUsdPath( "/" ), children );
        ASSERT_TRUE( 1 == children.size() && "World" == children[ 0 ] );
        layer.GetChildren( CUsdPath( "/World/A" ), children );
        ASSERT_TRUE( children.empty() );

        CUsdValue typeName;
        ASSERT_TRUE( layer.GetField( CUsdPath( "/World/A" ), "typeName", typeName ) && "Mesh" == typeName.GetString() );
        ASSERT_FALSE( layer.GetField( CUsdPath( "/World/A" ), "nothing", typeName ) );
        ASSERT_FALSE( layer.GetField( CUsdPath( "/nothing" ), "typeName", typeName ) );

        // GetOrAddSpec on a path that exists gives the same spec
        const UInt32 count = layer.GetSpecCount();
        layer.GetOrAddSpec( CUsdPath( "/World/A" ), CUsdSpec::SPECTYPE_PRIM );
        ASSERT_TRUE( count == layer.GetSpecCount() );

        // the layer's own bookkeeping
        layer.SetIsCrate( true );
        layer.SetCrateVersion( 0, 8, 1 );
        UInt8 major = 9, minor = 9, patch = 9;
        layer.GetCrateVersion( major, minor, patch );
        ASSERT_TRUE( layer.IsCrate() && 0 == major && 8 == minor && 1 == patch );
        layer.SetTextVersion( "1.0" );
        ASSERT_TRUE( "1.0" == layer.GetTextVersion() );
        layer.AddWarning( "a warning" );
        ASSERT_TRUE( 1 == layer.GetWarnings().size() );

        // equivalence ignores the order of the specs and the bookkeeping, and names the difference
        CUsdLayer same;
        UsdStartLayer( same );
        UsdAddPrim( same, "/World", 0, "Xform" );
        UsdAddPrim( same, "/World/A", 0, "Mesh" );
        UsdAddPrim( same, "/World/B", 1, "" );
        UsdAddAttribute( same, "/World/A", "size", "double", UsdReal( CUsdValue::SCALAR_DOUBLE, 2.0 ) );
        CORE::CString difference;
        ASSERT_TRUE( layer.IsEquivalentTo( same, difference ) && same.IsEquivalentTo( layer, difference ) );

        CUsdLayer changed = same;
        changed.GetOrAddSpec( CUsdPath( "/World/A.size" ), CUsdSpec::SPECTYPE_ATTRIBUTE ).SetField( "default", UsdReal( CUsdValue::SCALAR_DOUBLE, 3.0 ) );
        ASSERT_FALSE( layer.IsEquivalentTo( changed, difference ) );
        ASSERT_TRUE( difference.HasSubstr( "default" ) >= 0 && difference.HasSubstr( "/World/A.size" ) >= 0 );

        CUsdLayer extra = same;
        UsdAddPrim( extra, "/World/C", 0, "Mesh" );
        ASSERT_FALSE( layer.IsEquivalentTo( extra, difference ) );

        CUsdLayer missingField = same;
        missingField.GetOrAddSpec( CUsdPath( "/World/A" ), CUsdSpec::SPECTYPE_PRIM ).SetField( "kind", UsdToken( "component" ) );
        ASSERT_FALSE( layer.IsEquivalentTo( missingField, difference ) );

        layer.Clear();
        ASSERT_TRUE( 0 == layer.GetSpecCount() && !layer.IsCrate() && layer.GetWarnings().empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: a value representation packs its type, flags and payload and unpacks them again" )
    try
    {
        CUsdValueRep rep( 0 );
        ASSERT_TRUE( !rep.IsArray() && !rep.IsInlined() && !rep.IsCompressed() && !rep.IsArrayEdit() && 0 == rep.GetPayload() );
        const UInt64 raw = ( (UInt64) 1 << 63 ) | ( (UInt64) 1 << 62 ) | ( (UInt64) 1 << 61 ) | ( (UInt64) 23 << 48 ) | 0xABCDEF012345ull;
        rep = CUsdValueRep( raw );
        ASSERT_TRUE( rep.IsArray() && rep.IsInlined() && rep.IsCompressed() && !rep.IsArrayEdit() && 23 == rep.GetType() );
        ASSERT_TRUE( 0xABCDEF012345ull == rep.GetPayload() && raw == rep.GetBits() );
        ASSERT_TRUE( 0xEF012345u == rep.GetInlinedBits() );

        CUsdValueRep built( CUsdCrateTypes::TYPE_INT, true, false, 42 );
        ASSERT_TRUE( built.IsInlined() && !built.IsArray() && CUsdCrateTypes::TYPE_INT == built.GetType() && 42 == built.GetPayload() );
        built.SetIsCompressed();
        built.SetIsArrayEdit();
        ASSERT_TRUE( built.IsCompressed() && built.IsArrayEdit() && CUsdCrateTypes::TYPE_INT == built.GetType() && 42 == built.GetPayload() );
        ASSERT_TRUE( built == CUsdValueRep( built.GetBits() ) && !( built == CUsdValueRep( 0 ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Model: the crate type table names the types and knows which ones have arrays" )
    try
    {
        ASSERT_TRUE( 0 == strcmp( "unknown", CUsdCrateTypes::GetName( 999 ) ) );
        ASSERT_TRUE( GUCEF_NULL != CUsdCrateTypes::GetName( CUsdCrateTypes::TYPE_VEC3F ) && 0 != strcmp( "unknown", CUsdCrateTypes::GetName( CUsdCrateTypes::TYPE_VEC3F ) ) );
        ASSERT_TRUE( CUsdCrateTypes::SupportsArray( CUsdCrateTypes::TYPE_INT ) && CUsdCrateTypes::SupportsArray( CUsdCrateTypes::TYPE_VEC3F ) && CUsdCrateTypes::SupportsArray( CUsdCrateTypes::TYPE_TOKEN ) );
        ASSERT_FALSE( CUsdCrateTypes::SupportsArray( CUsdCrateTypes::TYPE_DICTIONARY ) );
        ASSERT_FALSE( CUsdCrateTypes::SupportsArray( CUsdCrateTypes::TYPE_TOKEN_LIST_OP ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
