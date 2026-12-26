/*
 * Twiddler.cpp
 *
 * Bit and byte manipulations
 *
 *
 * Copyright (C) 2018 Amit Kumar (amitkriit@gmail.com)
 * This program is part of the Wanhive IoT Platform.
 *
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#include "Twiddler.h"
#include <cctype>
#include <cstring>
#include <memory>

namespace {

const unsigned char bitCount_[256] = {
#define B2(n) n, n+1, n+1, n+2
#define B4(n) B2(n), B2(n+1), B2(n+1), B2(n+2)
#define B6(n) B4(n), B4(n+1), B4(n+1), B4(n+2)
		B6(0), B6(1), B6(1), B6(2) };

//Position of the first set bit in Nth byte (first entry is invalid)
const unsigned char bitOrdinal_[256] = {
#define P0 8
#define P(n) (n-1)
#define P1 P(1)
#define P2 P(2), P1
#define P3 P(3), P1, P2
#define P4 P(4), P1, P2, P3
#define P5 P(5), P1, P2, P3, P4
#define P6 P(6), P1, P2, P3, P4, P5
#define P7 P(7), P1, P2, P3, P4, P5, P6
#define P8 P(8), P1, P2, P3, P4, P5, P6, P7
		P0, P1, P2, P3, P4, P5, P6, P7, P8 };

/*
 * CRC-16/IBM-3740 (CRC-16/CCITT-FALSE): width=16 poly=0x1021 init=0xFFFF
 * refin=false refout=false xorout=0x0000 check=0x29B1
 * check is the CRC of the nine ASCII bytes "123456789".
 */
constexpr const uint16_t CRC16_TABLE[256] = { 0x0000, 0x1021, 0x2042, 0x3063,
		0x4084, 0x50A5, 0x60C6, 0x70E7, 0x8108, 0x9129, 0xA14A, 0xB16B, 0xC18C,
		0xD1AD, 0xE1CE, 0xF1EF, 0x1231, 0x0210, 0x3273, 0x2252, 0x52B5, 0x4294,
		0x72F7, 0x62D6, 0x9339, 0x8318, 0xB37B, 0xA35A, 0xD3BD, 0xC39C, 0xF3FF,
		0xE3DE, 0x2462, 0x3443, 0x0420, 0x1401, 0x64E6, 0x74C7, 0x44A4, 0x5485,
		0xA56A, 0xB54B, 0x8528, 0x9509, 0xE5EE, 0xF5CF, 0xC5AC, 0xD58D, 0x3653,
		0x2672, 0x1611, 0x0630, 0x76D7, 0x66F6, 0x5695, 0x46B4, 0xB75B, 0xA77A,
		0x9719, 0x8738, 0xF7DF, 0xE7FE, 0xD79D, 0xC7BC, 0x48C4, 0x58E5, 0x6886,
		0x78A7, 0x0840, 0x1861, 0x2802, 0x3823, 0xC9CC, 0xD9ED, 0xE98E, 0xF9AF,
		0x8948, 0x9969, 0xA90A, 0xB92B, 0x5AF5, 0x4AD4, 0x7AB7, 0x6A96, 0x1A71,
		0x0A50, 0x3A33, 0x2A12, 0xDBFD, 0xCBDC, 0xFBBF, 0xEB9E, 0x9B79, 0x8B58,
		0xBB3B, 0xAB1A, 0x6CA6, 0x7C87, 0x4CE4, 0x5CC5, 0x2C22, 0x3C03, 0x0C60,
		0x1C41, 0xEDAE, 0xFD8F, 0xCDEC, 0xDDCD, 0xAD2A, 0xBD0B, 0x8D68, 0x9D49,
		0x7E97, 0x6EB6, 0x5ED5, 0x4EF4, 0x3E13, 0x2E32, 0x1E51, 0x0E70, 0xFF9F,
		0xEFBE, 0xDFDD, 0xCFFC, 0xBF1B, 0xAF3A, 0x9F59, 0x8F78, 0x9188, 0x81A9,
		0xB1CA, 0xA1EB, 0xD10C, 0xC12D, 0xF14E, 0xE16F, 0x1080, 0x00A1, 0x30C2,
		0x20E3, 0x5004, 0x4025, 0x7046, 0x6067, 0x83B9, 0x9398, 0xA3FB, 0xB3DA,
		0xC33D, 0xD31C, 0xE37F, 0xF35E, 0x02B1, 0x1290, 0x22F3, 0x32D2, 0x4235,
		0x5214, 0x6277, 0x7256, 0xB5EA, 0xA5CB, 0x95A8, 0x8589, 0xF56E, 0xE54F,
		0xD52C, 0xC50D, 0x34E2, 0x24C3, 0x14A0, 0x0481, 0x7466, 0x6447, 0x5424,
		0x4405, 0xA7DB, 0xB7FA, 0x8799, 0x97B8, 0xE75F, 0xF77E, 0xC71D, 0xD73C,
		0x26D3, 0x36F2, 0x0691, 0x16B0, 0x6657, 0x7676, 0x4615, 0x5634, 0xD94C,
		0xC96D, 0xF90E, 0xE92F, 0x99C8, 0x89E9, 0xB98A, 0xA9AB, 0x5844, 0x4865,
		0x7806, 0x6827, 0x18C0, 0x08E1, 0x3882, 0x28A3, 0xCB7D, 0xDB5C, 0xEB3F,
		0xFB1E, 0x8BF9, 0x9BD8, 0xABBB, 0xBB9A, 0x4A75, 0x5A54, 0x6A37, 0x7A16,
		0x0AF1, 0x1AD0, 0x2AB3, 0x3A92, 0xFD2E, 0xED0F, 0xDD6C, 0xCD4D, 0xBDAA,
		0xAD8B, 0x9DE8, 0x8DC9, 0x7C26, 0x6C07, 0x5C64, 0x4C45, 0x3CA2, 0x2C83,
		0x1CE0, 0x0CC1, 0xEF1F, 0xFF3E, 0xCF5D, 0xDF7C, 0xAF9B, 0xBFBA, 0x8FD9,
		0x9FF8, 0x6E17, 0x7E36, 0x4E55, 0x5E74, 0x2E93, 0x3EB2, 0x0ED1, 0x1EF0 };

/*
 * CRC-32/ISO-HDLC: width=32 poly=0x04C11DB7 init=0xFFFFFFFF
 * refin=true refout=true xorout=0xFFFFFFFF check=0xCBF43926
 * check is the CRC of the nine ASCII bytes "123456789".
 */

constexpr const uint32_t CRC32_TABLE[256] = { 0x00000000, 0x77073096,
		0xEE0E612C, 0x990951BA, 0x076DC419, 0x706AF48F, 0xE963A535, 0x9E6495A3,
		0x0EDB8832, 0x79DCB8A4, 0xE0D5E91E, 0x97D2D988, 0x09B64C2B, 0x7EB17CBD,
		0xE7B82D07, 0x90BF1D91, 0x1DB71064, 0x6AB020F2, 0xF3B97148, 0x84BE41DE,
		0x1ADAD47D, 0x6DDDE4EB, 0xF4D4B551, 0x83D385C7, 0x136C9856, 0x646BA8C0,
		0xFD62F97A, 0x8A65C9EC, 0x14015C4F, 0x63066CD9, 0xFA0F3D63, 0x8D080DF5,
		0x3B6E20C8, 0x4C69105E, 0xD56041E4, 0xA2677172, 0x3C03E4D1, 0x4B04D447,
		0xD20D85FD, 0xA50AB56B, 0x35B5A8FA, 0x42B2986C, 0xDBBBC9D6, 0xACBCF940,
		0x32D86CE3, 0x45DF5C75, 0xDCD60DCF, 0xABD13D59, 0x26D930AC, 0x51DE003A,
		0xC8D75180, 0xBFD06116, 0x21B4F4B5, 0x56B3C423, 0xCFBA9599, 0xB8BDA50F,
		0x2802B89E, 0x5F058808, 0xC60CD9B2, 0xB10BE924, 0x2F6F7C87, 0x58684C11,
		0xC1611DAB, 0xB6662D3D, 0x76DC4190, 0x01DB7106, 0x98D220BC, 0xEFD5102A,
		0x71B18589, 0x06B6B51F, 0x9FBFE4A5, 0xE8B8D433, 0x7807C9A2, 0x0F00F934,
		0x9609A88E, 0xE10E9818, 0x7F6A0DBB, 0x086D3D2D, 0x91646C97, 0xE6635C01,
		0x6B6B51F4, 0x1C6C6162, 0x856530D8, 0xF262004E, 0x6C0695ED, 0x1B01A57B,
		0x8208F4C1, 0xF50FC457, 0x65B0D9C6, 0x12B7E950, 0x8BBEB8EA, 0xFCB9887C,
		0x62DD1DDF, 0x15DA2D49, 0x8CD37CF3, 0xFBD44C65, 0x4DB26158, 0x3AB551CE,
		0xA3BC0074, 0xD4BB30E2, 0x4ADFA541, 0x3DD895D7, 0xA4D1C46D, 0xD3D6F4FB,
		0x4369E96A, 0x346ED9FC, 0xAD678846, 0xDA60B8D0, 0x44042D73, 0x33031DE5,
		0xAA0A4C5F, 0xDD0D7CC9, 0x5005713C, 0x270241AA, 0xBE0B1010, 0xC90C2086,
		0x5768B525, 0x206F85B3, 0xB966D409, 0xCE61E49F, 0x5EDEF90E, 0x29D9C998,
		0xB0D09822, 0xC7D7A8B4, 0x59B33D17, 0x2EB40D81, 0xB7BD5C3B, 0xC0BA6CAD,
		0xEDB88320, 0x9ABFB3B6, 0x03B6E20C, 0x74B1D29A, 0xEAD54739, 0x9DD277AF,
		0x04DB2615, 0x73DC1683, 0xE3630B12, 0x94643B84, 0x0D6D6A3E, 0x7A6A5AA8,
		0xE40ECF0B, 0x9309FF9D, 0x0A00AE27, 0x7D079EB1, 0xF00F9344, 0x8708A3D2,
		0x1E01F268, 0x6906C2FE, 0xF762575D, 0x806567CB, 0x196C3671, 0x6E6B06E7,
		0xFED41B76, 0x89D32BE0, 0x10DA7A5A, 0x67DD4ACC, 0xF9B9DF6F, 0x8EBEEFF9,
		0x17B7BE43, 0x60B08ED5, 0xD6D6A3E8, 0xA1D1937E, 0x38D8C2C4, 0x4FDFF252,
		0xD1BB67F1, 0xA6BC5767, 0x3FB506DD, 0x48B2364B, 0xD80D2BDA, 0xAF0A1B4C,
		0x36034AF6, 0x41047A60, 0xDF60EFC3, 0xA867DF55, 0x316E8EEF, 0x4669BE79,
		0xCB61B38C, 0xBC66831A, 0x256FD2A0, 0x5268E236, 0xCC0C7795, 0xBB0B4703,
		0x220216B9, 0x5505262F, 0xC5BA3BBE, 0xB2BD0B28, 0x2BB45A92, 0x5CB36A04,
		0xC2D7FFA7, 0xB5D0CF31, 0x2CD99E8B, 0x5BDEAE1D, 0x9B64C2B0, 0xEC63F226,
		0x756AA39C, 0x026D930A, 0x9C0906A9, 0xEB0E363F, 0x72076785, 0x05005713,
		0x95BF4A82, 0xE2B87A14, 0x7BB12BAE, 0x0CB61B38, 0x92D28E9B, 0xE5D5BE0D,
		0x7CDCEFB7, 0x0BDBDF21, 0x86D3D2D4, 0xF1D4E242, 0x68DDB3F8, 0x1FDA836E,
		0x81BE16CD, 0xF6B9265B, 0x6FB077E1, 0x18B74777, 0x88085AE6, 0xFF0F6A70,
		0x66063BCA, 0x11010B5C, 0x8F659EFF, 0xF862AE69, 0x616BFFD3, 0x166CCF45,
		0xA00AE278, 0xD70DD2EE, 0x4E048354, 0x3903B3C2, 0xA7672661, 0xD06016F7,
		0x4969474D, 0x3E6E77DB, 0xAED16A4A, 0xD9D65ADC, 0x40DF0B66, 0x37D83BF0,
		0xA9BCAE53, 0xDEBB9EC5, 0x47B2CF7F, 0x30B5FFE9, 0xBDBDF21C, 0xCABAC28A,
		0x53B39330, 0x24B4A3A6, 0xBAD03605, 0xCDD70693, 0x54DE5729, 0x23D967BF,
		0xB3667A2E, 0xC4614AB8, 0x5D681B02, 0x2A6F2B94, 0xB40BBE37, 0xC30C8EA1,
		0x5A05DF1B, 0x2D02EF8D };

/*
 * CRC-64/ECMA-182: width=64 poly=0x42F0E1EBA9EA3693 init=0x0000000000000000
 * refin=false refout=false xorout=0x0000000000000000 check=0x6C40DF5F0B497347
 * check is the CRC of the nine ASCII bytes "123456789".
 */

static const uint64_t CRC64_TABLE[256] = { 0x0000000000000000,
		0x42F0E1EBA9EA3693, 0x85E1C3D753D46D26, 0xC711223CFA3E5BB5,
		0x493366450E42ECDF, 0x0BC387AEA7A8DA4C, 0xCCD2A5925D9681F9,
		0x8E224479F47CB76A, 0x9266CC8A1C85D9BE, 0xD0962D61B56FEF2D,
		0x17870F5D4F51B498, 0x5577EEB6E6BB820B, 0xDB55AACF12C73561,
		0x99A54B24BB2D03F2, 0x5EB4691841135847, 0x1C4488F3E8F96ED4,
		0x663D78FF90E185EF, 0x24CD9914390BB37C, 0xE3DCBB28C335E8C9,
		0xA12C5AC36ADFDE5A, 0x2F0E1EBA9EA36930, 0x6DFEFF5137495FA3,
		0xAAEFDD6DCD770416, 0xE81F3C86649D3285, 0xF45BB4758C645C51,
		0xB6AB559E258E6AC2, 0x71BA77A2DFB03177, 0x334A9649765A07E4,
		0xBD68D2308226B08E, 0xFF9833DB2BCC861D, 0x388911E7D1F2DDA8,
		0x7A79F00C7818EB3B, 0xCC7AF1FF21C30BDE, 0x8E8A101488293D4D,
		0x499B3228721766F8, 0x0B6BD3C3DBFD506B, 0x854997BA2F81E701,
		0xC7B97651866BD192, 0x00A8546D7C558A27, 0x4258B586D5BFBCB4,
		0x5E1C3D753D46D260, 0x1CECDC9E94ACE4F3, 0xDBFDFEA26E92BF46,
		0x990D1F49C77889D5, 0x172F5B3033043EBF, 0x55DFBADB9AEE082C,
		0x92CE98E760D05399, 0xD03E790CC93A650A, 0xAA478900B1228E31,
		0xE8B768EB18C8B8A2, 0x2FA64AD7E2F6E317, 0x6D56AB3C4B1CD584,
		0xE374EF45BF6062EE, 0xA1840EAE168A547D, 0x66952C92ECB40FC8,
		0x2465CD79455E395B, 0x3821458AADA7578F, 0x7AD1A461044D611C,
		0xBDC0865DFE733AA9, 0xFF3067B657990C3A, 0x711223CFA3E5BB50,
		0x33E2C2240A0F8DC3, 0xF4F3E018F031D676, 0xB60301F359DBE0E5,
		0xDA050215EA6C212F, 0x98F5E3FE438617BC, 0x5FE4C1C2B9B84C09,
		0x1D14202910527A9A, 0x93366450E42ECDF0, 0xD1C685BB4DC4FB63,
		0x16D7A787B7FAA0D6, 0x5427466C1E109645, 0x4863CE9FF6E9F891,
		0x0A932F745F03CE02, 0xCD820D48A53D95B7, 0x8F72ECA30CD7A324,
		0x0150A8DAF8AB144E, 0x43A04931514122DD, 0x84B16B0DAB7F7968,
		0xC6418AE602954FFB, 0xBC387AEA7A8DA4C0, 0xFEC89B01D3679253,
		0x39D9B93D2959C9E6, 0x7B2958D680B3FF75, 0xF50B1CAF74CF481F,
		0xB7FBFD44DD257E8C, 0x70EADF78271B2539, 0x321A3E938EF113AA,
		0x2E5EB66066087D7E, 0x6CAE578BCFE24BED, 0xABBF75B735DC1058,
		0xE94F945C9C3626CB, 0x676DD025684A91A1, 0x259D31CEC1A0A732,
		0xE28C13F23B9EFC87, 0xA07CF2199274CA14, 0x167FF3EACBAF2AF1,
		0x548F120162451C62, 0x939E303D987B47D7, 0xD16ED1D631917144,
		0x5F4C95AFC5EDC62E, 0x1DBC74446C07F0BD, 0xDAAD56789639AB08,
		0x985DB7933FD39D9B, 0x84193F60D72AF34F, 0xC6E9DE8B7EC0C5DC,
		0x01F8FCB784FE9E69, 0x43081D5C2D14A8FA, 0xCD2A5925D9681F90,
		0x8FDAB8CE70822903, 0x48CB9AF28ABC72B6, 0x0A3B7B1923564425,
		0x70428B155B4EAF1E, 0x32B26AFEF2A4998D, 0xF5A348C2089AC238,
		0xB753A929A170F4AB, 0x3971ED50550C43C1, 0x7B810CBBFCE67552,
		0xBC902E8706D82EE7, 0xFE60CF6CAF321874, 0xE224479F47CB76A0,
		0xA0D4A674EE214033, 0x67C58448141F1B86, 0x253565A3BDF52D15,
		0xAB1721DA49899A7F, 0xE9E7C031E063ACEC, 0x2EF6E20D1A5DF759,
		0x6C0603E6B3B7C1CA, 0xF6FAE5C07D3274CD, 0xB40A042BD4D8425E,
		0x731B26172EE619EB, 0x31EBC7FC870C2F78, 0xBFC9838573709812,
		0xFD39626EDA9AAE81, 0x3A28405220A4F534, 0x78D8A1B9894EC3A7,
		0x649C294A61B7AD73, 0x266CC8A1C85D9BE0, 0xE17DEA9D3263C055,
		0xA38D0B769B89F6C6, 0x2DAF4F0F6FF541AC, 0x6F5FAEE4C61F773F,
		0xA84E8CD83C212C8A, 0xEABE6D3395CB1A19, 0x90C79D3FEDD3F122,
		0xD2377CD44439C7B1, 0x15265EE8BE079C04, 0x57D6BF0317EDAA97,
		0xD9F4FB7AE3911DFD, 0x9B041A914A7B2B6E, 0x5C1538ADB04570DB,
		0x1EE5D94619AF4648, 0x02A151B5F156289C, 0x4051B05E58BC1E0F,
		0x87409262A28245BA, 0xC5B073890B687329, 0x4B9237F0FF14C443,
		0x0962D61B56FEF2D0, 0xCE73F427ACC0A965, 0x8C8315CC052A9FF6,
		0x3A80143F5CF17F13, 0x7870F5D4F51B4980, 0xBF61D7E80F251235,
		0xFD913603A6CF24A6, 0x73B3727A52B393CC, 0x31439391FB59A55F,
		0xF652B1AD0167FEEA, 0xB4A25046A88DC879, 0xA8E6D8B54074A6AD,
		0xEA16395EE99E903E, 0x2D071B6213A0CB8B, 0x6FF7FA89BA4AFD18,
		0xE1D5BEF04E364A72, 0xA3255F1BE7DC7CE1, 0x64347D271DE22754,
		0x26C49CCCB40811C7, 0x5CBD6CC0CC10FAFC, 0x1E4D8D2B65FACC6F,
		0xD95CAF179FC497DA, 0x9BAC4EFC362EA149, 0x158E0A85C2521623,
		0x577EEB6E6BB820B0, 0x906FC95291867B05, 0xD29F28B9386C4D96,
		0xCEDBA04AD0952342, 0x8C2B41A1797F15D1, 0x4B3A639D83414E64,
		0x09CA82762AAB78F7, 0x87E8C60FDED7CF9D, 0xC51827E4773DF90E,
		0x020905D88D03A2BB, 0x40F9E43324E99428, 0x2CFFE7D5975E55E2,
		0x6E0F063E3EB46371, 0xA91E2402C48A38C4, 0xEBEEC5E96D600E57,
		0x65CC8190991CB93D, 0x273C607B30F68FAE, 0xE02D4247CAC8D41B,
		0xA2DDA3AC6322E288, 0xBE992B5F8BDB8C5C, 0xFC69CAB42231BACF,
		0x3B78E888D80FE17A, 0x7988096371E5D7E9, 0xF7AA4D1A85996083,
		0xB55AACF12C735610, 0x724B8ECDD64D0DA5, 0x30BB6F267FA73B36,
		0x4AC29F2A07BFD00D, 0x08327EC1AE55E69E, 0xCF235CFD546BBD2B,
		0x8DD3BD16FD818BB8, 0x03F1F96F09FD3CD2, 0x41011884A0170A41,
		0x86103AB85A2951F4, 0xC4E0DB53F3C36767, 0xD8A453A01B3A09B3,
		0x9A54B24BB2D03F20, 0x5D45907748EE6495, 0x1FB5719CE1045206,
		0x919735E51578E56C, 0xD367D40EBC92D3FF, 0x1476F63246AC884A,
		0x568617D9EF46BED9, 0xE085162AB69D5E3C, 0xA275F7C11F7768AF,
		0x6564D5FDE549331A, 0x279434164CA30589, 0xA9B6706FB8DFB2E3,
		0xEB46918411358470, 0x2C57B3B8EB0BDFC5, 0x6EA7525342E1E956,
		0x72E3DAA0AA188782, 0x30133B4B03F2B111, 0xF7021977F9CCEAA4,
		0xB5F2F89C5026DC37, 0x3BD0BCE5A45A6B5D, 0x79205D0E0DB05DCE,
		0xBE317F32F78E067B, 0xFCC19ED95E6430E8, 0x86B86ED5267CDBD3,
		0xC4488F3E8F96ED40, 0x0359AD0275A8B6F5, 0x41A94CE9DC428066,
		0xCF8B0890283E370C, 0x8D7BE97B81D4019F, 0x4A6ACB477BEA5A2A,
		0x089A2AACD2006CB9, 0x14DEA25F3AF9026D, 0x562E43B4931334FE,
		0x913F6188692D6F4B, 0xD3CF8063C0C759D8, 0x5DEDC41A34BBEEB2,
		0x1F1D25F19D51D821, 0xD80C07CD676F8394, 0x9AFCE626CE85B507, };

constexpr size_t MAX_COBS_SRC_LENGTH = ((SIZE_MAX - 1) / 255 * 254);

}  // namespace

namespace wanhive {

unsigned int Twiddler::max(unsigned int x, unsigned int y) noexcept {
	return x ^ ((x ^ y) & -(x < y));
}

unsigned int Twiddler::min(unsigned int x, unsigned int y) noexcept {
	return y ^ ((x ^ y) & -(x < y));
}

bool Twiddler::isPower2(unsigned int x) noexcept {
	return x && !(x & (x - 1));
}

unsigned int Twiddler::modPow2(unsigned int n, unsigned int s) noexcept {
	return n & (s - 1);
}

unsigned int Twiddler::modExp2(unsigned int n, unsigned int exp) noexcept {
	const unsigned int d = 1U << exp;
	return n & (d - 1);
}

void Twiddler::exchange(unsigned int &x, unsigned int &y) noexcept {
	(((x) == (y)) || (((x) ^= (y)), ((y) ^= (x)), ((x) ^= (y))));
}

unsigned int Twiddler::power2Floor(unsigned int x) noexcept {
	if (x == 0) {
		return 0; //Invalid value
	} else if (isPower2(x)) {
		return x;
	} else {
		unsigned int p = 1;
		unsigned int r = 1;

		while (p && p <= x) {
			r = p;
			p <<= 1;
		}

		return r;
	}
}

unsigned int Twiddler::power2Ceil(unsigned int x) noexcept {
	if (x == 0) {
		return 1;
	} else if (isPower2(x)) {
		return x;
	} else {
		unsigned int r = 1;
		while (r && r < x) {
			r <<= 1;
		}
		return r;
	}
}

unsigned int Twiddler::ceiling(unsigned int n, unsigned int k) noexcept {
	return static_cast<unsigned int>((static_cast<unsigned long long>(n) + k - 1)
			/ k);
}

unsigned long Twiddler::mix(unsigned long i) noexcept {
	i = ~i + (i << 15); // i = (i << 15) - i - 1;
	i = i ^ (i >> 12);
	i = i + (i << 2);
	i = i ^ (i >> 4);
	i = i * 2057; // i = (i + (i << 3)) + (i << 11);
	i = i ^ (i >> 16);
	return (i & 0xffffffffUL);
}

unsigned long long Twiddler::mix(unsigned long long l) noexcept {
	l = (~l) + (l << 21); // l = (l << 21) - l - 1;
	l = l ^ (l >> 24);
	l = (l + (l << 3)) + (l << 8); // l * 265
	l = l ^ (l >> 14);
	l = (l + (l << 2)) + (l << 4); // l * 21
	l = l ^ (l >> 28);
	l = l + (l << 31);
	return l;
}

unsigned long long Twiddler::mix(unsigned long long x,
		unsigned long long y) noexcept {
	x += 0x9e3779b97f4a7c15ULL; // Prevents (0, 0) -> 0
	x ^= x >> 30;
	x *= 0xbf58476d1ce4e5b9ULL;
	x ^= y;
	x ^= x >> 27;
	x *= 0x94d049bb133111ebULL;
	x ^= x >> 31;
	return x;
}

unsigned long Twiddler::fold(unsigned long long x) noexcept {
	return static_cast<unsigned long>((x ^ (x >> 32)) & 0xffffffffUL);
}

unsigned long Twiddler::hash(unsigned long long l) noexcept {
	l = (~l) + (l << 18); // l = (l << 18) - l - 1;
	l = l ^ (l >> 31);
	l = l * 21; // l = (l + (l << 2)) + (l << 4);
	l = l ^ (l >> 11);
	l = l + (l << 6);
	l = l ^ (l >> 22);
	return static_cast<unsigned long>(l & 0xffffffffUL);
}

unsigned long Twiddler::hash(unsigned long long x,
		unsigned long long y) noexcept {
	return fold(mix(x, y));
}

unsigned long Twiddler::FNV1a32(const void *data, size_t bytes) noexcept {
	auto p = static_cast<const unsigned char*>(data);
	auto hash = 2166136261UL;
	for (size_t i = 0; data && (i < bytes); ++i) {
		hash = 16777619UL * (hash ^ p[i]);
	}
	return (hash & 0xffffffffUL);
}

unsigned long long Twiddler::FNV1a64(const void *data, size_t bytes) noexcept {
	auto p = static_cast<const unsigned char*>(data);
	auto hash = 14695981039346656037ULL;
	for (size_t i = 0; data && (i < bytes); ++i) {
		hash = 1099511628211ULL * (hash ^ p[i]);
	}
	return hash;
}

uint16_t Twiddler::crc16(const void *data, size_t length) noexcept {
	constexpr uint16_t INIT = 0xFFFF;
	auto bytes = static_cast<const uint8_t*>(data);
	auto crc = INIT;

	for (size_t i = 0; i < length; ++i) {
		const auto index = static_cast<uint8_t>(((crc >> 8) ^ bytes[i]) & 0xFF);
		crc = static_cast<uint16_t>((crc << 8) ^ CRC16_TABLE[index]);
	}
	return crc;
}

uint32_t Twiddler::crc32(const void *data, size_t length) noexcept {
	constexpr uint32_t INIT = 0xFFFFFFFF;
	constexpr uint32_t OUT = 0xFFFFFFFF;
	auto bytes = static_cast<const uint8_t*>(data);
	auto crc = INIT;

	for (size_t i = 0; i < length; ++i) {
		const auto index = static_cast<uint8_t>((crc ^ bytes[i]) & 0xFF);
		crc = static_cast<uint32_t>((crc >> 8) ^ CRC32_TABLE[index]);
	}

	return crc ^ OUT;
}

uint64_t Twiddler::crc64(const void *data, size_t length) noexcept {
	constexpr uint64_t INIT = 0x0000000000000000;
	auto bytes = static_cast<const uint8_t*>(data);
	auto crc = INIT;

	for (size_t i = 0; i < length; ++i) {
		const auto index = static_cast<uint8_t>(((crc >> 56) ^ bytes[i]) & 0xFF);
		crc = static_cast<uint64_t>((crc << 8) ^ CRC64_TABLE[index]);
	}

	return crc;
}

size_t Twiddler::cobsEncode(unsigned char *buffer, const void *source,
		size_t input, size_t output) noexcept {
	if (input > MAX_COBS_SRC_LENGTH) {
		return 0;
	}

	const auto cap = input + (input / 254) + 1;
	if (!buffer || (output < cap)) {
		return output ? 0 : cap;
	}

	if (!source && (input > 0)) {
		return 0;
	}

	size_t readIndex { 0 };
	size_t writeIndex { 1 };
	size_t codeIndex { 0 };
	unsigned char code { 1 };

	auto data = static_cast<const unsigned char*>(source);
	while (readIndex < input) {
		if (data[readIndex] == 0) {
			buffer[codeIndex] = code;
			code = 1;
			codeIndex = writeIndex++;
			readIndex++;
		} else {
			buffer[writeIndex++] = data[readIndex++];
			if (++code == 0xFF) {
				buffer[codeIndex] = code;
				code = 1;
				codeIndex = writeIndex++;
			}
		}
	}
	buffer[codeIndex] = code;
	return writeIndex;
}

size_t Twiddler::cobsEncodeLeft(unsigned char *buffer, size_t input,
		size_t capacity) noexcept {
	if (input > MAX_COBS_SRC_LENGTH) {
		return 0;
	}

	const auto cap = input + (input / 254) + 1;
	if (!buffer || (capacity < cap)) {
		return capacity ? 0 : cap;
	}

	const auto offset = capacity - input;
	if (input > 0 && offset > 0) {
		::memmove(buffer + offset, buffer, input);
	}

	size_t readIndex { offset };
	size_t writeIndex { 1 };
	size_t codeIndex { 0 };
	unsigned char code { 1 };

	while (readIndex < capacity) {
		if (buffer[readIndex] == 0) {
			buffer[codeIndex] = code;
			code = 1;
			codeIndex = writeIndex++;
			readIndex++;
		} else {
			buffer[writeIndex++] = buffer[readIndex++];
			if (++code == 0xFF) {
				buffer[codeIndex] = code;
				code = 1;
				codeIndex = writeIndex++;
			}
		}
	}
	buffer[codeIndex] = code;
	return writeIndex;
}

size_t Twiddler::cobsEncodeRight(unsigned char *buffer, size_t input,
		size_t capacity) noexcept {
	if (input > MAX_COBS_SRC_LENGTH) {
		return capacity;
	}

	const auto cap = input + (input / 254) + 1;
	if (!buffer || (capacity < cap)) {
		return capacity ? capacity : cap;
	}

	size_t writeIndex { capacity };
	if (input == 0) {
		buffer[--writeIndex] = 0x01;
		return writeIndex;
	}

	// Count the full length of the final non-zero run back to the last 0x00 (or start)
	size_t trailing { 0 };
	for (size_t i = input; i > 0; --i) {
		if (buffer[i - 1] == 0) {
			break;
		}
		++trailing;
	}
	if ((trailing > 0) && ((trailing % 254) == 0)) {
		buffer[--writeIndex] = 0x01;
	}

	size_t readIndex { input };
	unsigned char code { 1 };

	while (readIndex > 0) {
		const auto byte = buffer[--readIndex];
		if (byte == 0) {
			buffer[--writeIndex] = code;
			code = 1;
		} else {
			buffer[--writeIndex] = byte;
			if (++code == 0xFF) {
				buffer[--writeIndex] = code;
				code = 1;
			}
		}
	}
	buffer[--writeIndex] = code;
	return writeIndex;
}

size_t Twiddler::cobsDecode(void *buffer, const unsigned char *source,
		size_t input, size_t output) noexcept {
	if (!buffer || !source || (input == 0) || (output < (input - 1))) {
		return 0;
	}

	size_t readIndex { 0 };
	size_t writeIndex { 0 };

	auto decoded = static_cast<unsigned char*>(buffer);
	while (readIndex < input) {
		const uint8_t code = source[readIndex];
		if ((code == 0) || ((readIndex + code) > (input + 1))) {
			return 0;
		}
		readIndex++;

		for (uint8_t i = 1; i < code; ++i) {
			if ((source[readIndex] == 0) || (writeIndex >= output)) {
				return 0;
			}
			decoded[writeIndex++] = source[readIndex++];
		}
		if ((code < 0xFF) && (readIndex < input)) {
			if (writeIndex >= output) {
				return 0;
			}
			decoded[writeIndex++] = 0;
		}
	}
	return writeIndex;
}

size_t Twiddler::cobsDecode(unsigned char *buffer, size_t length) noexcept {
	return cobsDecode(buffer, buffer, length, length);
}

bool Twiddler::isBetween(unsigned int value, unsigned int from,
		unsigned int to) noexcept {
	if (from < to) {
		return (from < value && to > value);
	} else {
		return (from < value || to > value);
	}
}

bool Twiddler::isInRange(unsigned int value, unsigned int from,
		unsigned int to) noexcept {
	if (from <= to) {
		return (from <= value && to >= value);
	} else {
		return (from <= value || to >= value);
	}
}

uint32_t Twiddler::mask(uint32_t word, uint32_t bitmask, bool set) noexcept {
	//For superscalar CPUs: if (set) word |= mask; else word &= ~bitmask;
	return ((word & ~bitmask) | (-static_cast<uint32_t>(set) & bitmask));
}

uint32_t Twiddler::set(uint32_t word, uint32_t bitmask) noexcept {
	return word | bitmask;
}

uint32_t Twiddler::clear(uint32_t word, uint32_t bitmask) noexcept {
	return word & ~bitmask;
}

uint32_t Twiddler::test(uint32_t word, uint32_t bitmask) noexcept {
	return (word & bitmask);
}

uint32_t Twiddler::merge(uint32_t x, uint32_t y, uint32_t bitmask) noexcept {
	return x ^ ((x ^ y) & bitmask);
}

unsigned int Twiddler::mod8(unsigned int x) noexcept {
	return (x & 7);
}

unsigned int Twiddler::div8(unsigned int x) noexcept {
	return (x >> 3);
}

unsigned int Twiddler::mult8(unsigned int x) noexcept {
	return (x << 3);
}

unsigned int Twiddler::bitCount(unsigned char v) noexcept {
	return bitCount_[v];
}

unsigned int Twiddler::bitCount(uint32_t v) noexcept {
	uint8_t *p = (uint8_t*) &v;
	return bitCount(p[0]) + bitCount(p[1]) + bitCount(p[2]) + bitCount(p[3]);
}

unsigned int Twiddler::bitOrdinal(unsigned char v) noexcept {
	return bitOrdinal_[v];
}

unsigned int Twiddler::bitNSlots(unsigned int bits) noexcept {
	return ((bits + 7) >> 3);
}

unsigned int Twiddler::bitSlot(unsigned int index) noexcept {
	return div8(index);
}

unsigned char Twiddler::bitMask(unsigned int index) noexcept {
	return (1U << mod8(index));
}

void Twiddler::set(unsigned char *bits, unsigned int index) noexcept {
	bits[bitSlot(index)] |= bitMask(index);
}

void Twiddler::clear(unsigned char *bits, unsigned int index) noexcept {
	bits[bitSlot(index)] &= ~bitMask(index);
}

void Twiddler::toggle(unsigned char *bits, unsigned int index) noexcept {
	bits[bitSlot(index)] ^= bitMask(index);
}

bool Twiddler::test(const unsigned char *bits, unsigned int index) noexcept {
	return (bits[bitSlot(index)] & bitMask(index));
}

unsigned int Twiddler::toUpperCase(char *dest, const char *src) noexcept {
	unsigned int i = 0;
	for (; src[i]; ++i) {
		dest[i] = toupper(src[i]);
	}
	dest[i] = '\0';
	return i;
}

unsigned int Twiddler::toLowerCase(char *dest, const char *src) noexcept {
	unsigned int i = 0;
	for (; src[i]; ++i) {
		dest[i] = tolower(src[i]);
	}
	dest[i] = '\0';
	return i;
}

void Twiddler::xorString(unsigned char *dest, const unsigned char *s1,
		const unsigned char *s2, size_t length) noexcept {
	for (size_t i = 0; i < length; ++i) {
		dest[i] = s1[i] ^ s2[i];
	}
}

char* Twiddler::stripLast(char *s, char delimiter) noexcept {
	if (s) {
		auto last = strrchr(s, delimiter);
		if (last) {
			*last = '\0';
			return last;
		}
	}
	return nullptr;
}

char* Twiddler::removeWhitespace(char *s) noexcept {
	auto i = s;
	auto j = s;

	do {
		if (!isspace(static_cast<unsigned char>(*i))) {
			*(j++) = *i;
		}
	} while (*(i++));

	return s;
}

char* Twiddler::trim(char *s, size_t &len) noexcept {
	for (; isspace(static_cast<unsigned char>(*s)); ++s) {
		//Remove the leading white-spaces
	}

	auto sl = strlen(s);
	if (sl) {
		for (sl = (sl - 1); sl && isspace(static_cast<unsigned char>(s[sl]));
				--sl) {
			//Remove the trailing white-spaces
			s[sl] = '\0';
		}
		len = sl + 1;
		return s;
	} else { //All spaces
		len = 0;
		return s;
	}
}

size_t Twiddler::align(size_t size, size_t alignment) noexcept {
	if (alignment && !(alignment & (alignment - 1))) {
		return ((size + alignment - 1) & ~(alignment - 1));
	} else {
		return 0;
	}
}

bool Twiddler::aligned(const void *ptr, size_t alignment) noexcept {
	if (alignment && !(alignment & (alignment - 1))) {
		const auto addr = reinterpret_cast<uintptr_t>(ptr);
		return (addr & (alignment - 1)) == 0;
	} else {
		return false;
	}
}

bool Twiddler::fits(const void *ptr, size_t space, size_t alignment,
		size_t size) noexcept {
	if (ptr && (alignment && !(alignment & (alignment - 1)))) {
		auto probe = const_cast<void*>(ptr);
		auto remaining = space;
		return std::align(alignment, size, probe, remaining) == ptr;
	} else {
		return false;
	}
}

} /* namespace wanhive */
