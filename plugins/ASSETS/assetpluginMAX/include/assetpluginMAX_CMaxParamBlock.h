/*
 *  assetpluginMAX: the parameters of a parameter block object of a 3ds Max file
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

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXPARAMBLOCK_H
#define GUCEF_ASSETPLUGIN_MAX_CMAXPARAMBLOCK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H
#include "assetpluginMAX_CMaxScene.h"
#define GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H
#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXSCENE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace MAX {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The parameters of a parameter block object (a ParamBlock2 or a ParamBlock of the first generation) of a scene, by the
 *  numeric identifier of the parameter. The block refers to the scene it was loaded from, which has to outlive it.
 *
 *  A ParamBlock2 holds a chunk 0x0009 (descriptor identifier, block index) and a chunk 0x100E per parameter: parameter
 *  identifier, type, 11 bytes of flags and then the value (a number, a colour of 3 numbers, or an array: the element count and
 *  per element a marker byte and the value). A ParamBlock holds a container 0x0002 per parameter with the index (0x0003) and
 *  the value (0x0100 float, 0x0101 integer, 0x0104 reference slot).
 */
class GUCEF_ASSETPLUGIN_MAX_EXPORT_CPP CMaxParamBlock
{
    public:

    typedef GUCEF::vector< Int32 > TInt32Vector;

    CMaxParamBlock( void );

    /** Reads the parameters of the object; false when the object is not a parameter block */
    bool Load( const CMaxScene& scene, Int32 objectIndex );

    bool IsLoaded( void ) const;

    /** The descriptor of a ParamBlock2 (which block of which class it is); 0xFFFFFFFF for another kind of block */
    UInt32 GetDescriptorId( void ) const;

    /** The index of a ParamBlock2 among the blocks of its owner; -1 for another kind of block */
    Int32 GetBlockIndex( void ) const;

    bool HasParameter( UInt32 parameterId ) const;

    /** The value as a float32 (a number or the first value of a colour) */
    bool GetFloat( UInt32 parameterId, Float32& value ) const;

    bool GetInt( UInt32 parameterId, Int32& value ) const;

    /** 'count' float32 values (a colour is 3) */
    bool GetFloats( UInt32 parameterId, UInt32 count, Float32* values ) const;

    /** The elements of an array of integers: the number of elements, then per element a marker byte and the value */
    bool GetIntArray( UInt32 parameterId, TInt32Vector& values ) const;

    private:

    typedef GUCEF::map< UInt32, UInt32 > TIndexMap;

    private:

    const CMaxScene* m_scene;
    TIndexMap m_chunks;         // parameter identifier to the chunk with its value
    TIndexMap m_offsets;        // parameter identifier to the offset of the value in that chunk
    UInt32 m_descriptorId;
    Int32 m_blockIndex;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace MAX */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETPLUGIN_MAX_CMAXPARAMBLOCK_H ? */
