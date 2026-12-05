/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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

#ifndef ASSETWORKBENCHLIB_TESTAPP_TESTPHOTOBOOTH_H
#define ASSETWORKBENCHLIB_TESTAPP_TESTPHOTOBOOTH_H

/**
 *  The tests of the photobooth on the renderer of the run: the alpha that Ogre writes into the render texture for each kind of
 *  material the cooker makes, the coverage that difference matting gives for the same kinds, and the golden pictures of the four
 *  light presets that the seeded light rigs are compared with. The light rigs: the seeded rigs against those pictures, their data
 *  and settings, and the lights of a rig on the stage. The photos: tiles and matte, the background picture and its preview, the
 *  files of a shot with their names and the DDS files read by Ogre
 */
void PerformAssetWorkbenchPhotoboothTests( void );

#endif /* ASSETWORKBENCHLIB_TESTAPP_TESTPHOTOBOOTH_H ? */
