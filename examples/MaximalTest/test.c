#define SQOBF_IMPLEMENTATION
#include "sqobf.h"
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined( _WIN32 )
# include <windows.h>
static double nowSeconds( void )
{
	LARGE_INTEGER freq, counter;
	QueryPerformanceFrequency( &freq );
	QueryPerformanceCounter( &counter );
	return (double) counter.QuadPart / (double) freq.QuadPart;
}
#else
# include <sys/time.h>
static double nowSeconds( void )
{
	struct timeval tv;
	gettimeofday( &tv, NULL );
	return (double) tv.tv_sec + (double) tv.tv_usec * 1e-6;
}
#endif

static void dump( const char* title, const uint8_t* b, size_t n )
{
	printf( "%s: ", title );
	for ( size_t i = 0; i < n; i++ )
		printf( "%02X ", b[i] );
	printf( "\n" );
}

int main( void )
{
	const uint32_t key[32] = { 0x12345678, 0x9ABCDEF0, 0x0FEDCBA9, 0x87654321, 0xA1B2C3D4, 0x55667788, 0xCAFEBABE, 0xDEADBEEF, 0x0BADF00D, 0x13371337,
		0x31415926, 0x27182818, 0xABCDEF01, 0x10203040, 0x55667799, 0x99887766, 0x42424242, 0xDEADC0DE, 0xFEEDFACE, 0xC001D00D, 0xAA55AA55,
		0x55AA55AA, 0x0F0F0F0F, 0xF0F0F0F0, 0x11111111, 0x22222222, 0x33333333, 0x44444444, 0x89ABCDEF, 0x76543210, 0x01234567, 0x89ABCDEF };

	const uint32_t secret = 0x0BADC0DE;

	sqobf_ctx* ctx = sqobf_create( key, secret );
	if ( !ctx ) {
		puts( "sqobf_create failed" );
		return 1;
	}

	uint8_t data[] = { 0, 0, 0, 0, 0, 0, 0, 1 };

	dump( "  Original  ", data, sizeof( data ) );

	sqobf_apply( ctx, data, sizeof( data ) );
	dump( " Obfuscated ", data, sizeof( data ) );

	sqobf_setPos( ctx, 0 );
	sqobf_reverse( ctx, data, sizeof( data ) );
	dump( "Deobfuscated", data, sizeof( data ) );

	printf( "\n--- BENCHMARK ---\n" );
	const size_t benchSize = 1 * 1024 * 1024;
	const int	 iterations = 50;

	uint8_t* benchBuf = (uint8_t*) malloc( benchSize );
	if ( !benchBuf ) {
		fprintf( stderr, "malloc failed\n" );
		sqobf_zeroize( ctx );
		return 1;
	}
	for ( size_t i = 0; i < benchSize; ++i )
		benchBuf[i] = (uint8_t) i;

	uint8_t* originalBuf = (uint8_t*) malloc( benchSize );
	if ( !originalBuf ) {
		fprintf( stderr, "malloc failed\n" );
		free( benchBuf );
		sqobf_zeroize( ctx );
		return 1;
	}
	memcpy( originalBuf, benchBuf, benchSize );

	sqobf_setPos( ctx, 0 );
	sqobf_apply( ctx, benchBuf, benchSize );
	sqobf_setPos( ctx, 0 );
	sqobf_reverse( ctx, benchBuf, benchSize );

	double t0 = nowSeconds();
	for ( int i = 0; i < iterations; ++i ) {
		memcpy( benchBuf, originalBuf, benchSize );
		sqobf_setPos( ctx, 0 );
		sqobf_apply( ctx, benchBuf, benchSize );
	}
	double t1 = nowSeconds();
	double encMB = (double) benchSize * iterations / ( 1024.0 * 1024.0 );
	double encTime = t1 - t0;

	t0 = nowSeconds();
	for ( int i = 0; i < iterations; ++i ) {
		memcpy( benchBuf, originalBuf, benchSize );
		sqobf_setPos( ctx, 0 );
		sqobf_apply( ctx, benchBuf, benchSize );
		sqobf_setPos( ctx, 0 );
		sqobf_reverse( ctx, benchBuf, benchSize );
	}
	t1 = nowSeconds();
	double decTime = t1 - t0;

	double sqobfEncSpeed = encTime > 0.0 ? ( encMB / encTime ) : 0.0;
	double sqobfDecSpeed = decTime > 0.0 ? ( encMB / decTime ) : 0.0;

	printf( "sqobf Obfuscation:   %.2f MB/s\n", sqobfEncSpeed );
	printf( "sqobf Deobfuscation: %.2f MB/s\n", sqobfDecSpeed );

	free( benchBuf );
	free( originalBuf );
	sqobf_destroy( ctx );
	return 0;
}
