/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#ifndef GUCEF_ANIMATION_CRIGVALUE_H
#define GUCEF_ANIMATION_CRIGVALUE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_MATH_QUATERNIONS_H
#include "gucefMATH_quaternions.h"
#define GUCEF_MATH_QUATERNIONS_H
#endif /* GUCEF_MATH_QUATERNIONS_H ? */

#ifndef GUCEF_MATH_VECTORS_H
#include "gucefMATH_vectors.h"
#define GUCEF_MATH_VECTORS_H
#endif /* GUCEF_MATH_VECTORS_H ? */

#ifndef GUCEF_MATH_TRANSFORMS_H
#include "gucefMATH_transforms.h"
#define GUCEF_MATH_TRANSFORMS_H
#endif /* GUCEF_MATH_TRANSFORMS_H ? */

#ifndef GUCEF_ANIMATION_CRIGSPLINE_H
#include "gucefANIMATION_CRigSpline.h"
#define GUCEF_ANIMATION_CRIGSPLINE_H
#endif /* GUCEF_ANIMATION_CRIGSPLINE_H ? */

#ifndef GUCEF_ANIMATION_MACROS_H
#include "gucefANIMATION_macros.h"
#define GUCEF_ANIMATION_MACROS_H
#endif /* GUCEF_ANIMATION_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a value of a rig program holds */
enum ERigValueType
{
    RIGVALUE_NONE = 0       ,
    RIGVALUE_BOOL           ,       /**< stored as a number, 0 or 1 */
    RIGVALUE_INT            ,       /**< stored as a number, a whole one */
    RIGVALUE_FLOAT          ,       /**< a number of any precision ("float" and "double" of the rig units) */
    RIGVALUE_NAME           ,       /**< text */
    RIGVALUE_VECTOR         ,       /**< three numbers; as a rotator: pitch, yaw, roll in degrees */
    RIGVALUE_QUATERNION     ,
    RIGVALUE_TRANSFORM      ,
    RIGVALUE_ITEM           ,       /**< a bone of the hierarchy: its index, -1 for none */
    RIGVALUE_ITEMARRAY      ,       /**< bones of the hierarchy; the array type of RIGVALUE_ITEM elements */
    RIGVALUE_ARRAY          ,       /**< an array of values of one other type, see CRigValue::GetElementType() */
    RIGVALUE_SPLINE         ,       /**< a spline through points */

    RIGVALUE_COUNT                  /**< the number of types, not a type */
};
typedef enum ERigValueType TRigValueType;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A value of a rig program: the content of an output pin of a unit, of a literal input pin or of a variable. The
 *  type is set once when the program is bound (SetType()); after that the setters only store, and every function
 *  except the ones that take text or allocate is realtime-safe. A value of an array type allocates its capacity with
 *  ReserveItems() at bind time; adding items within the capacity does not allocate.
 *
 *  Arrays: the type RIGVALUE_ARRAY has an element type (SetArrayType()); an array of items is always the type
 *  RIGVALUE_ITEMARRAY. The elements are read and written by index as values of the element type (GetElement(),
 *  SetElement(), AddElement()...); ReserveElements() at bind time reserves the capacity, an array that grows beyond it
 *  allocates (the capacity of the arrays the instance makes is the bone count or more).
 *
 *  The numeric types (bool, int, float) share one storage, a Float64; reading a bool from a float is "not zero", and an
 *  int is a whole number. Components are the numbers inside a vector, quaternion or transform, addressed by an id from
 *  FindComponent(): vector x, y, z = 0, 1, 2 (pitch, yaw and roll are accepted as names of 0, 1, 2); quaternion x, y,
 *  z, w = 0..3; transform rotation x, y, z, w = 0..3, translation x, y, z = 4..6, scale x, y, z = 7..9.
 */
class GUCEF_ANIMATION_PUBLIC_CPP CRigValue
{
    public:

    typedef GUCEF::vector< Int32 > TItemVector;
    typedef MATH::TFloat32Transform3D TTransform;

    /** The first id of the translation components of a transform */
    static const UInt32 TransformTranslationComponent = 4;

    /** The first id of the scale components of a transform */
    static const UInt32 TransformScaleComponent = 7;

    CRigValue( void );

    explicit CRigValue( TRigValueType type );

    CRigValue( const CRigValue& src );

    ~CRigValue();

    CRigValue& operator=( const CRigValue& src );

    TRigValueType GetType( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Makes the value the default (zero, identity, no item, empty) of a type; allocates for the name */
    void SetType( TRigValueType type );

    static bool IsNumericType( TRigValueType type ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether a pin that wants a value of type 'wanted' can read a value of type 'actual' */
    static bool IsCompatible( TRigValueType wanted, TRigValueType actual ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The name of a type, "float", "vector"... */
    static const char* GetTypeName( TRigValueType type );

    /** The type of a name of a program variable ("float", "double", "int32", "bool", "vector", "quat", ...); false for an unknown name */
    static bool FindType( const CORE::CString& name, TRigValueType& type );

    /**
     *  As above, with the element type for array types: "floatArray", "transformArray", "itemArray", "TArray<FVector>",
     *  "struct array /Script/CoreUObject.Transform" and the like give RIGVALUE_ARRAY (RIGVALUE_ITEMARRAY for items)
     *  and the element type.
     */
    static bool FindType( const CORE::CString& name, TRigValueType& type, TRigValueType& elementType );

    /** The name of an array type of an element type as FindType() reads it: "floatArray", "itemArray"... */
    static CORE::CString GetArrayTypeName( TRigValueType elementType );

    /*---------------------------------------------------------------------*/
    /*  Numbers                                                             */
    /*---------------------------------------------------------------------*/

    Float64 GetNumber( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void SetNumber( Float64 value ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    bool GetBool( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void SetBool( bool value ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    Int32 GetInt( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void SetInt( Int32 value ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  Vectors, rotations, transforms                                      */
    /*---------------------------------------------------------------------*/

    const MATH::TFloat32Vector3D& GetVector( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void SetVector( const MATH::TFloat32Vector3D& value ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    const MATH::TFloat32Quaternion& GetQuaternion( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void SetQuaternion( const MATH::TFloat32Quaternion& value ) GUCEF_ANIMATION_REALTIME_CONTEXT;
    const TTransform& GetTransform( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void SetTransform( const TTransform& value ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  Text and bones                                                      */
    /*---------------------------------------------------------------------*/

    const CORE::CString& GetName( void ) const;
    void SetName( const CORE::CString& value );

    /** The bone of an item, -1 for none */
    Int32 GetItem( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void SetItem( Int32 bone ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    const TItemVector& GetItems( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Allocates the room for 'count' items */
    void ReserveItems( UInt32 count );
    void ClearItems( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** False, with nothing added, when the capacity from ReserveItems() is used up */
    bool AddItem( Int32 bone ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  Arrays and splines                                                  */
    /*---------------------------------------------------------------------*/

    /** Whether a type is an array type: RIGVALUE_ARRAY or RIGVALUE_ITEMARRAY */
    static bool IsArrayType( TRigValueType type ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The type of the elements of an array value, RIGVALUE_NONE when it has none yet or the value is no array */
    TRigValueType GetElementType( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Makes the value an empty array of an element type: RIGVALUE_ITEMARRAY for items, else RIGVALUE_ARRAY */
    void SetArrayType( TRigValueType elementType );

    void ReserveElements( UInt32 count );

    UInt32 GetElementCount( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    UInt32 GetElementCapacity( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Copies element 'index' into 'element', a value of the element type; false for an index out of range or another type */
    bool GetElement( UInt32 index, CRigValue& element ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    bool SetElement( UInt32 index, const CRigValue& element ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Appends an element; allocates when the capacity is used up */
    bool AddElement( const CRigValue& element ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    bool InsertElement( UInt32 index, const CRigValue& element ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    bool RemoveElementAt( UInt32 index ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Makes the array 'count' long: elements are cut off the end or default elements added */
    void ResizeElements( UInt32 count ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    void ClearElements( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    void ReverseElements( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The index of the first element that equals 'element', -1 for none */
    Int32 FindElement( const CRigValue& element ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** Whether two values of the same type hold the same content; numbers compare as numbers */
    bool IsEqualContent( const CRigValue& other ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    const CRigSpline& GetSpline( void ) const GUCEF_ANIMATION_REALTIME_CONTEXT;

    CRigSpline& AccessSpline( void ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /*---------------------------------------------------------------------*/
    /*  Copying and components                                              */
    /*---------------------------------------------------------------------*/

    /**
     *  Takes the content of 'src': the same type verbatim (an item array within the capacity), a number of another
     *  numeric type converted to the type of this value. False, nothing changed, for types that do not fit.
     */
    bool CopyContentFrom( const CRigValue& src ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /**
     *  The id of a component of a value type by name ("X", "Translation.Y", "Rotation.W", "Yaw"); the names are
     *  not case sensitive. False for a name the type does not have.
     */
    static bool FindComponent( TRigValueType type, const CORE::CString& name, UInt32& component );

    /** The number of components of a type: 3, 4, 10, else 0 */
    static UInt32 GetComponentCount( TRigValueType type ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    Float64 GetComponent( UInt32 component ) const GUCEF_ANIMATION_REALTIME_CONTEXT;
    void SetComponent( UInt32 component, Float64 value ) GUCEF_ANIMATION_REALTIME_CONTEXT;

    /** The text of the value, for logs */
    CORE::CString ToText( void ) const;

    private:

    TRigValueType m_type;
    Float64 m_number;
    MATH::TFloat32Vector3D m_vector;
    MATH::TFloat32Quaternion m_quaternion;
    TTransform m_transform;
    CORE::CString m_name;
    Int32 m_item;
    TItemVector m_items;
    UInt32 m_itemCapacity;
    TRigValueType m_elementType;
    GUCEF::vector< CRigValue > m_elements;
    CRigSpline m_spline;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ANIMATION_CRIGVALUE_H ? */
