/*
 *  AssetStoreConverterHook_TestApp: Test application for the converter hook of the primary asset store (AssetStoreConverterHook)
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

#ifndef TESTHOOKREVISIONS_H
#define TESTHOOKREVISIONS_H

/**
 *  A revision with a rig edit document published through the local service onto a pack of glTF models, converted by the
 *  real pipeline and cooked by the real Ogre cooker: the cooked skeleton names the bones of the document; a rollback of
 *  the outputs and making revision 0 current take them away again, making revision 1 current brings them back
 */
void PerformHookRevisionTests( void );

/**
 *  A store with both cooked areas filled by the real cookers of Ogre 1.x and OgreNext: an ogrenext-hlms overlay, the
 *  regenerations of both areas and of one of them, and an entry withheld for a changed base
 */
void PerformHookOgreNextRevisionTests( void );

#endif /* TESTHOOKREVISIONS_H ? */
