

CC = gcc
CFLAGS = -g -Wall `pkg-config --cflags gtk+-2.0`
LIBS = `pkg-config --libs gtk+-2.0`


OBJ_COMMUN = main.o interface.o callbacks.o support.o outils.o auth.o


MOD_PASSAGERS =

MOD_VOLS =

MOD_RESERVATIONS =

MOD_PERSONNEL =

MOD_AVIONS =

MOD_AEROPORTS =

OBJ = $(OBJ_COMMUN) $(MOD_PASSAGERS) $(MOD_VOLS) $(MOD_RESERVATIONS) \
      $(MOD_PERSONNEL) $(MOD_AVIONS) $(MOD_AEROPORTS)


carthage_app: $(OBJ)
	$(CC) -o carthage_app $(OBJ) $(LIBS)

main.o: main.c interface.h support.h
	$(CC) $(CFLAGS) -c main.c

interface.o: interface.c interface.h callbacks.h support.h
	$(CC) $(CFLAGS) -c interface.c

callbacks.o: callbacks.c callbacks.h interface.h support.h ecrans.h outils.h auth.h
	$(CC) $(CFLAGS) -c callbacks.c

support.o: support.c support.h
	$(CC) $(CFLAGS) -c support.c

outils.o: outils.c outils.h support.h
	$(CC) $(CFLAGS) -c outils.c

auth.o: auth.c auth.h
	$(CC) $(CFLAGS) -c auth.c



clean:
	rm -f *.o carthage_app
