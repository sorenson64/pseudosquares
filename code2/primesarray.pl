#!/usr/bin/perl -w
my $plimit=$ARGV[0];
my @primes=`primes 1 $plimit`;
my $plen= @primes;
my $format=(( ("%4d,"x10)."\n" )x(@primes/10) ).("%4d,"x(@primes % 10));
#print $format;
print "const int primeslen = $plen;\n";
print "const int primes[] = {\n";
printf $format."\n", @primes;
print "}\n";
